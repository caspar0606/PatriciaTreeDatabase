/*-------------------------------------------------------------- 
..Project: dict2
  csv.c :  
         = the implementation of module csv of the project
----------------------------------------------------------------*/

#include "csv.h"
#include "helper.h"
#include <string.h>
#include <stdlib.h>

// Maximum line length
#define CSV_BUFSZ 1024

/* splits a single CSV line (string) into an array of strings each in their respective field*/
void split_csv_line(const char *line_in, char *out[NUM_FIELDS]) {
    // Copy line to mutable buffer for editing
    char *line = dupstr(line_in);

    // Remove trailing newline or terminator
    chomp_crlf(line);

    // replaces commas in the csv string with NULL terminators, assigning each comma separated value to its own field 
    int coloumn = 0;
    char *p = line;
    char *start = p;
    for (; *p && (coloumn < NUM_FIELDS-1); p++) {
        if (*p == ',') {
            // when the char is a ',' replace it with null terminator and assign that string to out[coloumn]
            *p = '\0';
            out[coloumn++] = dupstr(start);
            start = p + 1;
        }
    }

    // last field
    out[coloumn++] = dupstr(start);

    // if fewer than NUM_FIELDS are found, fill empty spaces with empty string
    while (coloumn < NUM_FIELDS) {
        out[coloumn++] = dupstr("");
    }
    free(line);
}

/*gets a line from the input csv file and outputs an array with pointers to the values in their respective fields*/
int csv_read_record(FILE *fp, char *records_out[NUM_FIELDS]) {
    char buf[CSV_BUFSZ];

    //gets line
    if (safe_fgets(buf, sizeof(buf), fp) == 0) {
         return 0;
    }
    
    split_csv_line(buf, records_out);
    return 1;
}

/*Reads the query line from the input file*/
int read_query_line(FILE *fp, char **out_line) {
    static char buf[CSV_BUFSZ];
    if (fgets(buf, sizeof(buf), fp) == 0) {
        return 0;
    }
    //Strips newline and \r characters
    size_t len = strlen(buf);
    chomp_crlf(buf);


    //allocates and copies line information
    *out_line = (char*)xmalloc(len + 1);
    memcpy(*out_line, buf, len + 1);
    return 1;
}
