/* 
  main.c
 
  Created by 
  Caspar Stevenson (caspar@student.unimelb.edu.au)
  19/08/2025
 
  Entry point for dict2: builds a linked-list or Patricia tree dictionary
  from a CSV of Victorian addresses (35 fields) and performs lookups by key EZI_ADD.
  Reads queries (one per line) from stdin, writes matching records to the
  output file, and prints per-query stats to stdout:
  <query> --> <N> records found - comparisons: b<BITS> n<NODES> s<STRS>
 
  To run the program type:
    ./dict2 <stage(1 or 2)> <input.csv> <output.txt>
 
  Example:
    ./dict2 2 tests/dataset_22.csv output.txt < tests/test2.in
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "csv.h"
#include "address.h"
#include "dict.h"
#include "search.h"
#include "fields.h"
#include "helper.h"
#include "ptdict.h"

int main(int argc, char **argv){
    // check for valid input
    if (argc != 4) {
        fprintf(stderr, "Usage: %s 2 <input.csv> <output.txt>\n", argv[0]);
        return 1;
    }
    // create input and output file
    int stage = atoi(argv[1]);
    const char *input_path = argv[2];
    const char *output_path = argv[3];

    if ((stage != 1) && (stage != 2)) {
        fprintf(stderr, "Usage: %s <1 or 2> <input.csv> <output.txt>\n", argv[0]);
        return 1;
    }

    // raises error if open file failure
    FILE *fin = fopen(input_path, "r");
    if (!fin) {
        perror("fopen input");
        return 1;
    }
    FILE *fout = fopen(output_path, "w");
    if (!fout) {
        perror("fopen output");
        fclose(fin);
        return 1;
    }

    // initialise dictionaries
    ptTree_t ptTree;
    dict_t dict;

    //initialises dict based on stage
    if (stage == 1) {
        init_dict(&dict, COL_EZI_ADD);
    }

    if (stage == 2) {
        init_ptTree(&ptTree, COL_EZI_ADD);
    }

    // read and store header labels
    char *headers[NUM_FIELDS] = {0};
    if (csv_read_record(fin, headers) == 0) {
        fprintf(stderr, "Error: failed to read header\n");
        fclose(fin);
        fclose(fout);
        return 1;
    }

    // store a header copy in relevant dict
    if (stage == 1) {
        for (int i = 0; i < NUM_FIELDS; i++) {
            dict.headers[i] = dupstr(headers[i]);
        } 
    } else if (stage == 2) {
        for (int i = 0; i < NUM_FIELDS; i++) {
            ptTree.headers[i] = dupstr(headers[i]);
        }
    }

    // read all records, create addresses, append to relevant dict
    char *fields[NUM_FIELDS] = {0};

    while (csv_read_record(fin, fields) == 1) {
        address_t *address = addr_from_fields(fields);
        if (stage == 1) {
            insert_node(&dict, address);
        } else if (stage == 2) {
            insert_ptnode(&ptTree, address);
        }

        //frees intermediate fields array
        for (int i = 0; i < NUM_FIELDS; i++) {
            free(fields[i]);
            fields[i] = NULL;
          }
    }
    fclose(fin);

    // process search queries from stdin  
    char *query = NULL;  
    
    while (read_query_line(stdin, &query) == 1) {
        // print query to output file
        fprintf(fout, "%s\n", query);

        // process search based on stage
        searchResult_t result;
        init_search(&result);
        if (stage == 1) {
            dict_search_exact(&dict, query, &result);
            // uses bestMatches to ensure compatibility across stages
            result.bestMatches = result.numCollected;
        }
        else if (stage == 2) {
            ptTree_search(&ptTree, query, &result);
        }
        address_t **bestMatches;
        if (stage == 1) {
            bestMatches = result.matched;
        }
        else if (stage == 2) {
            bestMatches = shortestDistance(&result);
        }



        // no result matches
        if (result.bestMatches == 0) {
            fprintf(fout, "NOTFOUND\n");
        } else {
            for (int i = 0; i < result.bestMatches; i++) {
                   addr_print_line(fout, bestMatches[i], 
                   (const char **)headers);
                }
        }

        // ensures correct bit comparisons
        if (stage == 1) {
            result.stats.bitcmps -= result.bestMatches;
        }

        // print stdout 
        printf("%s --> %zu records found - comparisons: b%zu n%zu s%zu\n", 
        query, result.bestMatches, result.stats.bitcmps, 
        result.stats.nodes, result.stats.strcmps);

        // free search result, query, and matches from memory
        if (stage == 2) {
        free(bestMatches);
        }
        freeSearch(&result);
        free(query);
        query = NULL;
    }

    // close file, free headers and relevant dictionary
    fclose(fout);
    if (stage == 1) {
        free_dict(&dict);
    } else {
        free_ptTree(&ptTree);
    }
    for (int i = 0; i < NUM_FIELDS; i++) {
            free(headers[i]);
        } 

    return 0;
}
