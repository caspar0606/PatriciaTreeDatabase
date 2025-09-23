/*-------------------------------------------------------------- 
..Project: dict2
  dict.c :  
         = the implementation of linked list of the project
----------------------------------------------------------------*/
#include "dict.h"
#include "address.h"
#include "helper.h"
#include <stdlib.h>

/* initialise the dictionary and store the key */
void init_dict(dict_t *dict, int key_col) {
  dict->head = NULL;
  dict->tail = NULL;
  dict->key_col = key_col;
  dict->size = 0;
  for (int i = 0; i < NUM_FIELDS; i++) {
    dict->headers[i] = NULL;
  }
}


/*Inserts a node in the dictionary*/
void insert_node(dict_t *dict, address_t *data) {
  //Initialises the node
  node_t *node = (node_t*)xmalloc(sizeof(node_t));
  node->data = data;
  node->next = NULL;

  //Checks if dictionary head is null
  if (!dict->head) {
    dict->head = node;
  } else {
    dict->tail->next = node;
  }

  //Reassigns tail to node
  dict->tail = node;
  dict->size++;
}


/*Frees the dictionary from memory, along with it's data*/
void free_dict(dict_t *dict) {
  node_t *current = dict->head;
  
  //Loops through dictionary freeing data and then node
  while (current != NULL) {
    node_t *next = current->next;
    addr_free(current->data);
    free(current);
    current = next;
  }

  //Frees header information 
  for (int i = 0; i < NUM_FIELDS; i++) {
    free(dict->headers[i]);
    dict->headers[i] = NULL;
  }

  //Sets all other data to null
  dict->head = NULL;
  dict->tail = NULL;
  dict->size = 0;
}





