
/*-------------------------------------------------------------- 
..Project: dict2
    search.c :  
            = the implementation of module search of the project
----------------------------------------------------------------*/
#include "search.h"
#include "helper.h"
#include "ptdict.h"
#include <string.h>
#include <stdint.h>
#include <stdlib.h>

/*
append matched result into the data for both stages
*/
void appendAddresses(void *data, searchResult_t *result, int type) {
    address_t *address = (address_t *)data;
    addressInfo_t *addressInfo = (addressInfo_t *)data;

    //increases size of matches array if the number of matches reaches the cap
    if (result->numCollected == result->cap) {
        size_t newcap;
        //Doubles memory allocation, or initialises cap to 8
        if (result->cap != 0) {
            newcap = result->cap * 2;
        } else {
            newcap = 8;
        }
        // Patricia tree implementation
        if (type == 2) {
        //reallocates addressInfos array to larger size (newcap)
        addressInfo_t **tmp = (addressInfo_t**)realloc(result->addressInfos, newcap * sizeof(*tmp));
        if (!tmp) {
            perror("realloc"); 
            exit(1); 
        }
        result->addressInfos = tmp;
        result->cap = newcap;
    
    }
    // linked list implementation
    if (type == 1) {
        //reallocates matched array to larger size (newcap)
        address_t **tmp = (address_t**)realloc(result->matched, newcap * sizeof(*tmp));
        if (!tmp) {
            perror("realloc"); 
            exit(1); 
        }
        result->matched = tmp;
        result->cap = newcap;
    }
    }
    if (type == 1) {
    //appends new result to matched array
    result->matched[result->numCollected++] = address;
    }
    if (type == 2) {
    //appends new result to addressInfos array
    result->addressInfos[result->numCollected] = addressInfo;
    result->numCollected++;
    }
  }



/*
Initialise a search result datatype
*/
void init_search(searchResult_t *result) {
    result->addressInfos = xmalloc(sizeof(addressInfo_t**));
    result->numCollected = 0;
    result->cap = 0;
    result->key = NULL;
    result->keyBits = 0;
    result->shortestDistance = MAXUINT;
    result->bestMatches = 0;
    result->matched = NULL;
    result->stats.nodes = 0;
    result->stats.strcmps = 0;
    result->stats.bitcmps = 0;
}

/* 
Compare and accumulate string and bit counter into stats, return
result (-1 if a<b, 1 if a>b, 0 if equal)
*/
int counted_cmp_and_accumulate(const char *node_key, const char *key, searchStats_t *stats) {
    stats->strcmps += 1;
    unsigned int bits = 0;
    int result = bitstr_cmp(node_key, (strlen(node_key) + 1) * BITS_PER_BYTE, key, (strlen(key) + 1) * BITS_PER_BYTE, &bits);
    stats->bitcmps += bits + 1;
    return result;
}

/*
exact match lookup over the list using the dict's key column
*/
void dict_search_exact(const dict_t *dict, const char *key, searchResult_t *out) {
    for (node_t *current = dict->head; current; current = current->next) {
        // count node access
        out->stats.nodes += 1; 
        const char *node_key = current->data->s[dict->key_col];

        if (counted_cmp_and_accumulate(node_key, key, &out->stats) == 0) {
            // exact match, append matched result in data
            appendAddresses(current->data, out, 1); 
        }
    }
}

/* Searches through a ptTree returning both exact and partial matches via searchResult*/
void ptTree_search(const ptTree_t *ptTree, const char *key, searchResult_t *out) {

  // calculates query key bit-prefix and it's length
  unsigned int keyBits = (strlen(key) + 1) * BITS_PER_BYTE;
  unsigned char *keyPrefix = createStem(key, 0, keyBits, keyBits);
  out->key = keyPrefix;
  out->keyBits = keyBits;

  // initialises query node for traversal comparison
  ptnode_t *query = xmalloc(sizeof(ptnode_t));
  query->key = key;
  query->data = NULL;
  query->size = 0;
  init_ptnode(query, NULL, NULL);
  
  // returns if tree is empty
  if (!(ptTree->root)) {
    return;
  }

  ptnode_t *curr = ptTree->root;

  //loops through the tree 
  while(curr) {
    // increment node accesses
    out->stats.nodes += 1;

    unsigned int mismatchIndex = 0;
    int offBit;

    // returns value of mismatched bit and if it occured in or at the end of the prefix
    offBit = bitstr_cmp(curr->prefix, curr->prefixBits, query->prefix,  
    query->prefixBits, &mismatchIndex);

    if ((offBit == BITCMP_EQUAL) && curr->data) {
      //Attaches exact match to result
      bitstr_cmp(curr->key, strlen(curr->key) * BITS_PER_BYTE, out->key, out->keyBits, &mismatchIndex);
      out->stats.bitcmps = mismatchIndex;
      addressInfo_t *addressInfo = xmalloc(sizeof(addressInfo_t));
      addressInformation(addressInfo, curr, out);
      appendAddresses(addressInfo, out, 2);
      free_ptnode(query);
      return;
    }

    // recalculates prefix post-comparison and traverses tree
    if (((curr->left) || (curr->right)) && offBit > 0) {
      update_prefix(query, curr->prefixBits);

      if (offBit == BITCMP_NEXT_0) {
        curr = curr->left; 
        continue;
      } else {
        curr = curr->right;
        continue;
      }
    }
    break;
    }

    // mismatch has occured mid-prefix
    int bitcmps = 0;

    // calculates bit comparisons between key and query 
    bitstr_cmp(curr->key, strlen(curr->key) * BITS_PER_BYTE, out->key,  
    out->keyBits, &bitcmps);
    out->stats.bitcmps = bitcmps + 1;

    // traverses tree to collect data
    traverseTree(curr, query, out);
    out->stats.nodes--;

    free_ptnode(query);
}

/* frees searchResult struct */
void freeSearch(searchResult_t *result) {
  for (int i = 0; i < result->numCollected; i++) {
    if (!result->matched && result->addressInfos[i]) {
      free(result->addressInfos[i]->prefix);
    }
    // checks stage compatibility
    if (!result->matched) {
    free(result->addressInfos[i]);
    }
  }
  free(result->matched);
  free(result->addressInfos);
  free(result->key);
}


/* recursively traverses tree post-prefix mismatch collecting data at each valid node */
void traverseTree(ptnode_t *ptNode, ptnode_t *query, searchResult_t *out) {
    if (ptNode) {
        out->stats.nodes += 1;
        if (ptNode->data) {
            // appends address information to results 
            addressInfo_t *addressInfo = xmalloc(sizeof(addressInfo_t));
            addressInformation(addressInfo, ptNode, out);
            appendAddresses(addressInfo, out, 2);
        }
        traverseTree(ptNode->left, query, out);
        traverseTree(ptNode->right, query, out);
    }
}

/* Intialises addressInformation struct for address and auxiliary information */
void addressInformation(addressInfo_t *addressInfo, ptnode_t *ptNode, searchResult_t *out) {
    addressInfo->addresses = ptNode->data;
    addressInfo->size = ptNode->size;

    // calculates prefix and prefix bits of the full key at ptNode
    addressInfo->prefixBits = ((strlen(ptNode->key) + 1) * BITS_PER_BYTE);
    addressInfo->prefix = createStem(ptNode->key, 0, addressInfo->prefixBits, addressInfo->prefixBits);

    // creates a local string copy of both node key and query key for edit distance calculation
    char *key_str = bit_to_str(addressInfo->prefix, addressInfo->prefixBits);
    char *query_str  = bit_to_str(out->key, out->keyBits);

    addressInfo->editDistance = editDistance(key_str, query_str, addressInfo->prefixBits, out->keyBits);
    //initialises and updates shortest edit distance
    if (out->shortestDistance == MAXUINT) {
      out->shortestDistance = addressInfo->editDistance;
    } else if (addressInfo->editDistance < out->shortestDistance) {
      out->shortestDistance = addressInfo->editDistance;
    }
    out->stats.strcmps += 1;

    free(key_str);
    free(query_str);
}

/* determines keys (and subsequent entries) with the shortest edit distance */
address_t **shortestDistance(searchResult_t *result) {

  // NULL check
  if (!result || result->numCollected == 0) {
    result->bestMatches = 0;
    return NULL;
  }

    // allocates space for new address pointers based on address array size
    result->bestMatches = 0;
    size_t cap = 8;
    address_t **addresses = xmalloc(cap * sizeof(address_t*));
    for (size_t i = 0; i < result->numCollected; i++) {
     addressInfo_t *ai = result->addressInfos[i];

    if (!ai) continue;
        for (int j = 0; j < ai->size; j++) {
         if (ai->editDistance == result->shortestDistance &&
          ai->addresses[j] != NULL) {

           // increases cap based on array size
           if (result->bestMatches == cap) {
            cap *= 2;
            addresses = xrealloc(addresses, cap * sizeof(address_t*));
          }
            addresses[result->bestMatches++] = ai->addresses[j];
         }
      }
  }
    // shrinks to exact size
   if (result->bestMatches > 0) {
     addresses = xrealloc(addresses, result->bestMatches * sizeof(address_t*));
  } else {
      free(addresses);
      addresses = NULL;
  }
  return addresses;
}


