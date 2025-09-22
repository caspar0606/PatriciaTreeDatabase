/*-------------------------------------------------------------- 
..Project: dict2
  csv.h :  
         = the interface of module csv of the project
    Note: read one line, split into exactly 35 fields
----------------------------------------------------------------*/
#ifndef CSV_H
#define CSV_H

#include <stdio.h>
#include "fields.h"

#define CSV_BUFSZ 1024


/* splits and assigns one csv line into an array of values based on their fields*/
void split_csv_line(const char *line_in, char *out[NUM_FIELDS]);

/* reads one CSV record line and splits into exactly NUM_FIELDS 
strings (malloc'd), return 1 if success, else return 0*/
int csv_read_record(FILE *fp, char *records_out[NUM_FIELDS]);

//Reads a full line from fp, returns malloc'd string without trailing \r?\n
int read_query_line(FILE *fp, char **out_line);

#endif
