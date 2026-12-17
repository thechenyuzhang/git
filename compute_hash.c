#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

// Hash manipulation functions in hash_functions.c
void hash(char *hash_val, long block_size);
int check_hash(const char *hash1, const char *hash2, long block_size);

#ifndef MAX_BLOCK_SIZE
    #define MAX_BLOCK_SIZE 1024
#endif

/* Converts hexstr, a string of hexadecimal digits, into hash_val, an an 
 * array of char.  Each pair of digits in hexstr is converted to its 
 * numeric 8-bit value and stored in an element of hash_val.
 * Preconditions: 
 *    - hash_val must have enough space to store block_size elements
 *    - hexstr must be block_size * 2 characters in length
 */

void xstr_to_hash(char *hash_val, char *hexstr, int block_size) {
    for(int i = 0; i < block_size*2; i += 2) {
        char str[3];
        str[0] = hexstr[i];
        str[1] = hexstr[i + 1];
        str[2] = '\0';
        hash_val[i/2] = strtol(str, NULL, 16);
    }
}

// Print the values of hash_val in hex
void show_hash(char *hash_val, long block_size) {
    for(int i = 0; i < block_size; i++) {
        printf("%.2hhx ", hash_val[i]);
    }
    printf("\n");
}


int main(int argc, char **argv) {
    if (argc != 2 && argc != 3) {
        fprintf(stderr, "Usage: compute_hash BLOCK_SIZE [ COMPARISON_HASH ]\n");
        return EXIT_FAILURE;
    }

    char *end;
    errno = 0;
    long block_size = strtol(argv[1], &end, 10);
    if (!isdigit((unsigned char)argv[1][0]) || *end != '\0' ||
        errno == ERANGE || block_size < 1 || block_size > MAX_BLOCK_SIZE) {
        fprintf(stderr, "Block size must be an integer from 1 to %d.\n", MAX_BLOCK_SIZE);
        return EXIT_FAILURE;
    }

    char expected[MAX_BLOCK_SIZE];
    if (argc == 3) {
        size_t digits = (size_t)block_size * 2;
        if (strlen(argv[2]) != digits ||
            strspn(argv[2], "0123456789abcdefABCDEF") != digits) {
            fprintf(stderr, "Expected %zu hexadecimal digits.\n", digits);
            return EXIT_FAILURE;
        }
        xstr_to_hash(expected, argv[2], block_size);
    }

    char hash_val[MAX_BLOCK_SIZE];
    hash(hash_val, block_size);
    if (ferror(stdin)) {
        perror("Reading input");
        return EXIT_FAILURE;
    }
    printf("\n");
    show_hash(hash_val, block_size);
    if (argc == 3) {
        printf("%d\n", check_hash(hash_val, expected, block_size));
    }
    return EXIT_SUCCESS;
}
