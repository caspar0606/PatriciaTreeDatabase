/*-------------------------------------------------------------- 
..Project: dict2
  helper.h :  
         = the interface of module helper function of the project
----------------------------------------------------------------*/
#ifndef HELPER_H
#define HELPER_H


#include <stddef.h>
#include <stdio.h>

/* Number of bits in a single character. */
#define BITS_PER_BYTE 8
#define NO_MISMATCH 0

/* bit comparison result codes */
typedef enum {
    BITCMP_EQUAL = 0,        // both prefixes equal (and same length) or s1 contains s2
    BITCMP_MISMATCH_0 = -1,  // mismatch inside prefix string1 bit == 0 at mismatch 
    BITCMP_MISMATCH_1 = -2,  // mismatch inside prefix string1 bit == 1 at mismatch 
    BITCMP_NEXT_0 = 1,       // s2 is longer and next bit of s2 after common prefix is 0 
    BITCMP_NEXT_1 = 2        // s2 is longer and next bit of s2 after common prefix is 1 
} bitcmp_t;

/* wrapper functions */
void *xmalloc(size_t size);
void *xcalloc(size_t nmemb, size_t size);
void *xrealloc(void *ptr, size_t size);
char *dupstr(const char *string);
void chomp_newline(char *string);
void chomp_crlf(char *string);
int safe_fgets(char *buf, size_t bufsz, FILE *fp);

/* provided functions */
int getBit(char *s, unsigned int bitIndex, unsigned int prefixBits);
unsigned char *createStem(char *oldKey, unsigned int startBit, unsigned int numBits, 
                          unsigned int maxBits);
int editDistance(char *str1, char *str2, int n, int m);
int min(int a, int b, int c);

/* used for bit handling */
int bitstr_cmp(const unsigned char *string1, unsigned int prefixBits1,
               const unsigned char *string2, unsigned int prefixBits2,
               unsigned int *mismatchIndex);
char *bit_to_str(const unsigned char *bits, unsigned int nbits);
#endif
