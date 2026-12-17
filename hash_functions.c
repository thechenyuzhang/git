#include <stdio.h>
#include <string.h>

/* Each lane accumulates every block_size-th byte. */
void hash(char *hash_val, long block_size) {
    memset(hash_val, 0, (size_t)block_size);
    long lane = 0;
    int byte;
    while ((byte = getchar()) != EOF) {
        hash_val[lane] ^= (unsigned char)byte;
        if (++lane == block_size) {
            lane = 0;
        }
    }
}

/* Return the first mismatch, or block_size when all lanes agree. */
int check_hash(const char *hash1, const char *hash2, long block_size) {
    for (int i = 0; i < block_size; ++i) {
        if (hash1[i] != hash2[i]) return i;
    }
    return (int)block_size;
}
