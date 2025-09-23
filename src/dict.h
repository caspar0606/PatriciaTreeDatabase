/*-------------------------------------------------------------- 
..Project: dict2
  dict.h :  
         = the interface of linked list dictionary of the project
    Note: preserve file order, single pass build
----------------------------------------------------------------*/
#ifndef DICT_H
#define DICT_H

#include <stddef.h>
#include "address.h"
#include "fields.h"

// linked list
typedef struct node {
    address_t *data;
    struct node *next;
} node_t;

typedef struct dict {
    node_t *head;
    node_t *tail;
    size_t size;
    int key_col;                 // column index used for key (EZI_ADD)
    char *headers[NUM_FIELDS];   // header labels from file
} dict_t;

/*
dict operation: initialise, insert, free
*/
void init_dict(dict_t *dict, int key_col);
void insert_node(dict_t *dict, address_t *data);
void free_dict(dict_t *dict);

#endif
