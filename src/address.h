/*-------------------------------------------------------------- 
..Project: dict1
  address.h :  
         = the interface of module address of the project
    Note: struct holding one address row, with space-efficient 
        strings + x,y as long double
----------------------------------------------------------------*/

#ifndef ADDRESS_H
#define ADDRESS_H

#include <stdio.h>
#include "fields.h"

typedef struct address {
    // store as strings for all except x,y which are long doubles
    char *s[NUM_FIELDS];
    long double x;
    long double y;
} address_t;

// stores the information from the fields into an address struct
address_t *addr_from_fields(char *fields[NUM_FIELDS]);

// free the memory of the address
void addr_free(address_t *address);

/* Prints one record line in the format:
--> PFI: <..> || EZI_ADD: <..> || ... || x: <%.5Lf> || y: <%.5Lf> || 
Uses the exact field order defined by indices in fields.h */
void addr_print_line(FILE *out, const address_t *address, const char *labels[NUM_FIELDS]);

#endif
