/*-------------------------------------------------------------- 
..Project: dict2
  search.h :  
         = the implementation of module search of the project
----------------------------------------------------------------*/
#ifndef SEARCH_H
#define SEARCH_H

#include <stddef.h>
#include "address.h"
#include "ptdict.h"
#include "dict.h"
#include "helper.h"

#define MAXUINT 4294967295

// for stdout
typedef struct searchStats {
    size_t nodes;   // +1 per visited patricia tree node
    size_t strcmps; // +1 per visited key comparision
    size_t bitcmps; // number of bit accesses
} searchStats_t;

typedef struct addressInfo {
    address_t **addresses;     // array of addresses
    int size;                  // number of addresses
    int editDistance;          // edit distance of key from query
    unsigned char *prefix;     // bit prefix of key
    unsigned int prefixBits;   // length of bit prefix of key
} addressInfo_t;

typedef struct searchResult {
    unsigned char *key;                    // query key in bits
    unsigned int keyBits;                  // length of query key in bits
    unsigned int shortestDistance;         // shortest edit distance between key and query
    int bestMatches;                       // number of shortest distance matches
    addressInfo_t **addressInfos;          // array of address infos
    size_t numCollected;                   // number of partial/exact matches
    size_t cap;                            // capacity of matched[]
    searchStats_t stats;                   // comparison and access statistics
    address_t **matched;                   // dynamic array of matched results

} searchResult_t;

/* shared functions */
void appendAddresses(void *data, searchResult_t *result, int type);
void init_search(searchResult_t *result);
void freeSearch(searchResult_t *result);

/* linked list functions */
int counted_cmp_and_accumulate(const char *node_key, const char *key, searchStats_t *stats);
void dict_search_exact(const dict_t *dict, const char *key, searchResult_t *out);

/* Patricia tree functions */
void ptTree_search(const ptTree_t *ptTree, const char *key, searchResult_t *out);
void traverseTree(ptnode_t *ptNode, ptnode_t *query, searchResult_t *out);
void addressInformation(addressInfo_t *addressInfo, ptnode_t *ptNode, searchResult_t *out);
address_t **shortestDistance(searchResult_t *result);

#endif
