/*-------------------------------------------------------------- 
..Project: dict1
  address.c :  
         = the implementation of module address of the project
----------------------------------------------------------------*/

#include "address.h"
#include "helper.h"
#include <string.h>
#include <stdlib.h>

/*Assigns a 2D array of strings (the field values) into an address_t struct*/
address_t *addr_from_fields(char *fields[NUM_FIELDS]) {
    address_t *address = (address_t*) xmalloc(sizeof(address_t));

    //assign each field into it's respective array location (empty string if NULL)
    for (int i = 0; i < NUM_FIELDS; i++) {
        address->s[i] = dupstr(fields[i] ? fields[i] : "");
    }
    //initialises coordinate fields for x and y
    address->x = 0.0L;
    address->y = 0.0L;

    //parses and stores x and y coordinates if not empty, converting from string to long double
    if (address->s[COL_X][0] != '\0') {
        address->x = strtold(address->s[COL_X], NULL);
    }
    if (address->s[COL_Y][0] != '\0') {
        address->y = strtold(address->s[COL_Y], NULL);
    }

    return address;
}

/*Frees an address struct from memory*/
void addr_free(address_t *address) {
    if (!address) return;
    for (int i = 0; i < NUM_FIELDS; i++) {
        free(address->s[i]);
    }
    free(address);
}

/*Prints out the address in a line*/

/*Prints out the address in a line*/
void addr_print_line(FILE *out, const address_t *address, const char *labels[NUM_FIELDS]) {
    fputs("--> ", out);
    
    //Iterates through each field in the address struct
    for (int i = 0; i < NUM_FIELDS; ++i) {

        //checks if it is the long for either x/y coordinate, prints the x or y in the address struct
        if (i == COL_X) {
            // numeric print for x
            fprintf(out, "%s: %.5Lf || ", labels[i], address->x);
        } else if (i == COL_Y) {
            // numeric print for y
            fprintf(out, "%s: %.5Lf || ", labels[i], address->y);
    
        } else {
            // everything else is stored/printed as string, checks if null
            const char *value = address->s[i] ? address->s[i] : "";
            fprintf(out, "%s: %s || ", labels[i], value);
        }
    }
    fputc('\n', out);
}


