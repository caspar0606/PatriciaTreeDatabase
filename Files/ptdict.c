/*-------------------------------------------------------------- 
..Project: dict2
  dict.c :  
         = the implementation of patricia tree dictionary of the project
----------------------------------------------------------------*/
#include "ptdict.h"
#include "address.h"
#include "helper.h"
#include <stdlib.h>
#include <string.h>

/* Initialises the Patricia Tree */
void init_ptTree(ptTree_t *ptTree, int key_col) {
  ptTree->root = NULL;
  ptTree->key_col = key_col;
  // contains headers for printing information
  for (int i = 0; i < NUM_FIELDS; i++) {
    ptTree->headers[i] = NULL;
  }
}

/* initialises a node using a node pointer, address, and it's respective tree */
void init_ptnode(ptnode_t *ptnode, address_t *address, ptTree_t *ptTree) {
  if (ptTree) {
    // ensures compatibility with search node
    ptnode->data = xmalloc(sizeof(address_t*));
    ptnode->data[0] = address;
    ptnode->key = ptnode->data[0]->s[ptTree->key_col];
    ptnode->size = 1;
  } 

  ptnode->left = NULL;
  ptnode->right = NULL;

  // creates the prefix (in bits) and calculates prefix length (in bits)
  ptnode->prefixBits = (strlen(ptnode->key) + 1) * BITS_PER_BYTE;
  ptnode->prefix = createStem(ptnode->key, 0, ptnode->prefixBits, ptnode->prefixBits);
}

/* creates a semi-shallow copy of a node */
void copy_ptnode(ptnode_t *n1, ptnode_t *n2) {
  n2->prefixBits = n1->prefixBits;
  n2->size = n1->size;

  // creates a deep copy of the original prefix (node 1) into the copy (node 2) using memcpy
  size_t prefixBytes = (n2->prefixBits + BITS_PER_BYTE - 1) / BITS_PER_BYTE;
  n2->prefix = xmalloc(prefixBytes);
  memcpy(n2->prefix, n1->prefix, prefixBytes);

  n2->data = n1->data;
  n2->key = n1->key;
  n2->left = n1->left;
  n2->right = n1->right;
}

/* frees a ptnode */
void free_ptnode(ptnode_t *ptnode) {
  free(ptnode->prefix);
  free(ptnode->data);
  free(ptnode);
}

/* updates the prefix of a node after comparison using the mismatch index */
void update_prefix(ptnode_t *ptnode, unsigned int index) {
  // checks validity with createStem function
  if ((!ptnode) || (index >= ptnode->prefixBits)) {
    return;
  } 

  // memory copy to handle null byte/over-read errors
  unsigned int oldPrefixBytes = (ptnode->prefixBits + BITS_PER_BYTE - 1) / BITS_PER_BYTE;
  unsigned char *old_prefix = (unsigned char *)malloc(oldPrefixBytes);
  if (!old_prefix) {
      fprintf(stderr, "malloc failed in update_prefix\n");
      return;
  }
  memcpy(old_prefix, ptnode->prefix, oldPrefixBytes);


  // assigns length and checks if 0
  unsigned int length = ptnode->prefixBits - index;
  if (length == 0) {
    // handles 0 length
    free(ptnode->prefix);
    ptnode->prefix = NULL;
    ptnode->prefixBits = 0;
    free(old_prefix);
    return;
  }

  free(ptnode->prefix);

  unsigned int oldPrefixBits = ptnode->prefixBits;    
  // creates new prefix starting at mismatch until the end of the prefix
  ptnode->prefix = createStem(old_prefix, index, length, oldPrefixBits);
  ptnode->prefixBits = length;
  free(old_prefix);
}

/* inserts a node into the ptTree using an address */
void insert_ptnode(ptTree_t *ptTree, address_t *address) {
  ptnode_t *new = xmalloc(sizeof(ptnode_t));
  init_ptnode(new, address, ptTree);
  
  // assigns to root if non-existent
  if (!(ptTree->root)) {
    ptTree->root = new;
    return;
  }

  ptnode_t *curr = ptTree->root;

  //loops through the tree 
  while(curr != NULL) {
    unsigned int mismatchIndex = 0;
    int offBit;

    // returns value of mismatched bit and if it occured in or at the end of the prefix
    offBit = bitstr_cmp(curr->prefix, curr->prefixBits, new->prefix,  
    new->prefixBits, &mismatchIndex);

    if (offBit == BITCMP_EQUAL) {
      // assigns new node data to pre-existing node with the same EZI_ADD
      curr->data = xrealloc(curr->data, sizeof(address_t*) * ((curr->size) + 1));
      curr->data[curr->size] = new->data[0];
      curr->size++;
      curr->key = curr->data[0]->s[ptTree->key_col];
      free_ptnode(new);
      return;
    }

    // recalculates prefix post-comparison and traverses tree
    if (((curr->left) || (curr->right)) && offBit > 0) {
      update_prefix(new, curr->prefixBits);

      if (offBit == BITCMP_NEXT_0) {
        curr = curr->left; 
        continue;
      } else {
        curr = curr->right;
        continue;
      }
    }
    
    // copies current to a new node
    ptnode_t *new_root = xmalloc(sizeof(ptnode_t));
    copy_ptnode(curr, new_root);

    // assigns the current-copy (new_root) and the new node (new) as children of current (curr)
    if (offBit == BITCMP_MISMATCH_1) {
      curr->left = new;
      curr->right = new_root;
    } else {
      curr->left = new_root;
      curr->right = new;
    }

    // recalculates prefix of the current-copy (new_root) and the new data, removing the common part
    update_prefix(new_root, mismatchIndex);
    update_prefix(new, mismatchIndex);

    // recalculates prefix of the current node into the common bits between the new_root and new data
    curr->prefixBits = mismatchIndex;

    // memory copy to handle null byte/over-read errors
    size_t oldBytes = (curr->prefixBits + 7) / BITS_PER_BYTE;
    unsigned char *old_prefix = xmalloc(oldBytes);
    memcpy(old_prefix, curr->prefix, oldBytes);

    if (!old_prefix) {
      old_prefix = (char*) '0';
    }
    free(curr->prefix);

    curr->prefix = createStem(old_prefix, 0, curr->prefixBits, oldBytes * BITS_PER_BYTE);
    free(old_prefix);

    curr->data = NULL;
    curr->size = 0;
    return;
  }
}

// frees the entire tree
void free_ptTree(ptTree_t *tree) {
  if (!tree) return;

  free_node(tree->root);
  tree->root = NULL;

  // Free tree headers
  for (int i = 0; i < NUM_FIELDS; i++) {
    if (tree->headers[i]) {
      free(tree->headers[i]);
      tree->headers[i] = NULL;
    }
  }
}

 // frees all nodes recursively
    void free_node(ptnode_t *node) {
        if (!node) return;

        free_node(node->left);
        free_node(node->right);

        // Free prefix buffer
        if (node->prefix) {
            free(node->prefix);
        }

        // free all address_t structs and their strings
        if (node->data) {
            for (int i = 0; i < node->size; i++) {
                if (node->data[i]) {
                    for (int j = 0; j < NUM_FIELDS; j++) {
                        if (node->data[i]->s[j]) {
                            free(node->data[i]->s[j]);
                        }
                    }
                    free(node->data[i]);
                }
            }
            free(node->data);
        }

        // Free the node itself
        free(node);
    }
