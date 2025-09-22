/*-------------------------------------------------------------- 
..Project: dict2
    helper.c :  
         = the implementation of module helper function of the project
----------------------------------------------------------------*/
#include "helper.h"
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <assert.h>

/*
Allocate exactly n bytes or terminate the program on failure.
Returns pointer to the allocated block (never NULL).
*/
void *xmalloc(size_t size) {
    void *p = malloc(size);
    assert(p);
    return p;
}

/*
Allocate an array of nmemb elements each of 'size' bytes,
zero-initialized, or terminate on failure.
Returns pointer to the allocated block (never NULL).
*/
void *xcalloc(size_t nmemb, size_t size) {
    void *p = calloc(nmemb, size);
    assert(p);
    return p;
}

void *xrealloc(void *ptr, size_t size) {
    void *p = realloc(ptr, size);
    assert(p);
    return p;
}

/* Acts as a wrapper of strdup that checks if the string is NULL.
Make a heap-allocated duplicate of the constant string 's'
using an exact-length allocation (strlen(s) + 1) to include NULL character.
Returns newly allocated NULL-terminated copy, or NULL if s == NULL.
*/
char *dupstr(const char *string) {
    if (!string) {
        return NULL;
    }
    size_t len = strlen(string);
    char *duplicate = (char*) xmalloc(len + 1);
    memcpy(duplicate, string, (len + 1));
    return duplicate;
}

/*
If the last character of a string is '\n', remove it in place.
*/
void chomp_newline(char *string) {
    if (!string) {
        return;
    }
    size_t len = strlen(string);
    //Checks if the last character of the string is a newline character
    if (len && (string[len-1] == '\n')) {
        string[len-1] = '\0';
    }
}

/*
Removes any trailing newline sequence from a string.
*/
void chomp_crlf(char *string) {
    if (!string) {
        return;
    }
    size_t len = strlen(string);
    //checks if the last character of the string is a newline or \r character
    while (len && (string[len-1] == '\n' || string[len-1] == '\r')) {
        string[--len] = '\0';
    }
}

/*
A wrapper around fgets that returns 1 if a line was 
read (not NULL), 0 on EOF or error.
*/
int safe_fgets(char *buf, size_t bufsz, FILE *fp) {
    if (!fgets(buf, bufsz, fp)) return 0;
    return 1;
}

/* returns the bit at a bitIndex in the string, bounded by prefixBits */
int getBit(char *s, unsigned int bitIndex, unsigned int prefixBits){
    assert(s);
    unsigned int byte = bitIndex / BITS_PER_BYTE;
    unsigned int indexFromLeft = bitIndex % BITS_PER_BYTE;
    /* 
        Since we split from the highest order bit first, the bit we are interested
        will be the highest order bit, rather than a bit that occurs at the end of the
        number. 
    */

    // solves the issue of getBit trying to read past the allocated string
    unsigned int totalBytes = (prefixBits + 7) / BITS_PER_BYTE;
    if (byte >= totalBytes) {
        fprintf(stderr, "Warning: bitIndex %u exceeds prefix length %u bits\n", bitIndex, prefixBits);
        return 0;
    }

    unsigned int offset = (BITS_PER_BYTE - (indexFromLeft) - 1) % BITS_PER_BYTE;
    unsigned char byteOfInterest = s[byte];
    unsigned int offsetMask = (1 << offset);
    unsigned int maskedByte = (byteOfInterest & offsetMask);
    /*
        The masked byte will still have the bit in its original position, to return
        either 0 or 1, we need to move the bit to the lowest order bit in the number.
    */
    unsigned int bitOnly = maskedByte >> offset;
    return bitOnly;
}

/* Allocates new memory to hold the numBits specified and fills the allocated
    memory with the numBits specified starting from the startBit of the oldKey
    array of bytes. */
unsigned char *createStem(char *oldKey, unsigned int startBit, unsigned int numBits, unsigned int maxBits){
    assert(numBits > 0 && startBit >= 0 && oldKey);
    int extraBytes = 0;
    if((numBits % BITS_PER_BYTE) > 0){
        extraBytes = 1;
    }

    // assigns total number of bytes that can be read
    int totalBytes = (numBits / BITS_PER_BYTE) + extraBytes;
    unsigned char *newStem = xmalloc(sizeof(char) * (totalBytes));
    memset(newStem, 0, totalBytes); 
    
    for(unsigned int i = 0; i < numBits; i++){
        // breaks if it is attempting to read past maximum number of bits
        if (startBit + i >= maxBits) {
            break;
        }
        unsigned int indexFromLeft = i % BITS_PER_BYTE;
        unsigned int offset = (BITS_PER_BYTE - indexFromLeft - 1) % BITS_PER_BYTE;
        unsigned int bitMaskForPosition = 1 << offset;
        unsigned int bitValueAtPosition = getBit(oldKey, startBit + i, maxBits);
        unsigned int byteInNewStem = i / BITS_PER_BYTE;
        newStem[byteInNewStem] |= bitMaskForPosition * bitValueAtPosition;
    }
    return newStem;
}

/* Returns min of 3 integers 
    reference: https://www.geeksforgeeks.org/edit-distance-in-c/ */
int min(int a, int b, int c) {
    if (a < b) {
        if(a < c) {
            return a;
        } else {
            return c;
        }
    } else {
        if(b < c) {
            return b;
        } else {
            return c;
        }
    }
}

/* Returns the edit distance of two strings
    reference: https://www.geeksforgeeks.org/edit-distance-in-c/ */
int editDistance(char *str1, char *str2, int n, int m){
    assert(m >= 0 && n >= 0 && (str1 || m == 0) && (str2 || n == 0));
    // Declare a 2D array to store the dynamic programming
    // table
    int dp[n + 1][m + 1];

    // Initialize the dp table
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= m; j++) {
            // If the first string is empty, the only option
            // is to insert all characters of the second
            // string
            if (i == 0) {
                dp[i][j] = j;
            }
            // If the second string is empty, the only
            // option is to remove all characters of the
            // first string
            else if (j == 0) {
                dp[i][j] = i;
            }
            // If the last characters are the same, no
            // modification is necessary to the string.
            else if (str1[i - 1] == str2[j - 1]) {
                dp[i][j] = min(1 + dp[i - 1][j], 1 + dp[i][j - 1],
                    dp[i - 1][j - 1]);
            }
            // If the last characters are different,
            // consider all three operations and find the
            // minimum
            else {
                dp[i][j] = 1 + min(dp[i - 1][j], dp[i][j - 1],
                    dp[i - 1][j - 1]);
            }
        }
    }

    // Return the result from the dynamic programming table
    return dp[n][m];
}

/*counts bit comparisons and index of mismatch using sign to indicate location 
of mismatch:
returns negative if mismatch is mid-prefix : -1 for str1 = 0 at mismatch, -2 if = 1.
returns positive if mismatch is end-prefix: 1 for str2 = 0 at mismatch+1, 2 if = 1 .
mismatchIndex is also used as a bitAccess counter*/
int bitstr_cmp(const unsigned char *string1, unsigned int prefixBits1,
               const unsigned char *string2, unsigned int prefixBits2,
               unsigned int *mismatchIndex) {

    // determines total number of bits based on the shorter string
    unsigned int totalBits;
    if (prefixBits1 < prefixBits2) {
        totalBits = prefixBits1;
    } else {
        totalBits = prefixBits2;
    }

    for (unsigned int bitIndex = 0; bitIndex < totalBits; ++bitIndex) {
        int ba = getBit((char*)string1, bitIndex, prefixBits1);
        int bb = getBit((char*)string2, bitIndex, prefixBits2);

        // on bitmismatch return value of bit inequality and mismatch index
        if (ba != bb) {
            *mismatchIndex = bitIndex;
            if (ba == 0) {
                return BITCMP_MISMATCH_0;
            } else {
                return BITCMP_MISMATCH_1;
            }
        }
    }

    // if all bits in the shorter prefix match determine by length
    if (prefixBits1 == prefixBits2) {
        *mismatchIndex = totalBits;
        return BITCMP_EQUAL;
    } else if (prefixBits1 > prefixBits2) {
        *mismatchIndex = totalBits;
        return BITCMP_EQUAL;
    } else {
        // if the second prefix is longer, return the indicator for it's next bit after mismatch
        *mismatchIndex = prefixBits2;
        unsigned int nextBit = getBit((char*)string2, totalBits, prefixBits2);
        if (nextBit == 1) {
            return BITCMP_NEXT_1;
        } else {
            return BITCMP_NEXT_0;
        }
    }
}

/* converts bit buffers in to strings */
char *bit_to_str(const unsigned char *bits, unsigned int nbits) {
    // one char per bit and the null byte
    char *s = xmalloc(nbits + 1);  
    for (unsigned int i = 0; i < nbits; i++) {
        //gets specific bit in the buffer and appends the correct character
        int b = getBit((char*)bits, i, nbits);
        if (b == 1) {
            s[i] = '1';
        } else {
            s[i] = '0';
        }
    }
    s[nbits] = '\0';
    return s;
}
