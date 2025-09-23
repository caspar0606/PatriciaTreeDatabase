/*-------------------------------------------------------------- 
..Project: dict2
  tdict.h :  
         = the interface of patricia tree dictionary of the project
    Note: preserve file order, single pass build
----------------------------------------------------------------*/
#ifndef TDICT_H
#define TDICT_H

#include <stddef.h>
#include "address.h"
#include "fields.h"

// Patricia tree node
typedef struct ptnode {
    struct ptnode *left;        // Left Child
    struct ptnode *right;       // Right Child
    unsigned char *prefix;      // Prefix in bits (from EZI_ADD)
    unsigned char *key;         // search key
    unsigned int prefixBits;    // Bit length of Prefix 
    int size;                   // Number of addresses stored
    address_t **data;           // Array of addresses
} ptnode_t;

typedef struct ptTree {
    ptnode_t *root;              // Root node
    int key_col;                 // column index used for key (EZI_ADD)
    char *headers[NUM_FIELDS];   // header labels from file
} ptTree_t;

/*
Patricia tree operations 
*/
void init_ptTree(ptTree_t *ptTree, int key_col);
void init_ptnode(ptnode_t *ptnode, address_t *address, ptTree_t *ptTree);
void copy_ptnode(ptnode_t *n1, ptnode_t *n2);
void free_ptnode(ptnode_t *ptnode);
void update_prefix(ptnode_t *ptnode, unsigned int index);
void insert_ptnode(ptTree_t *ptTree, address_t *address);
void free_node(ptnode_t *node);
void free_ptTree(ptTree_t *tree);

#endif
