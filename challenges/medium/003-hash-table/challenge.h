#ifndef CHALLENGE_H
#define CHALLENGE_H

#include <stddef.h>

#define HASH_TABLE_SIZE 101

/**
 * @brief Hash table node structure
 */
struct HashNode {
    char* key;               ///< Key string
    int value;               ///< Value
    struct HashNode* next;   ///< Next node in collision chain
};

/**
 * @brief Hash table structure
 */
struct HashTable {
    struct HashNode* buckets[HASH_TABLE_SIZE];  ///< Array of bucket chains
    size_t size;                                  ///< Number of entries
};

struct HashTable* create_hash_table(void);
int hash_put(struct HashTable* table, const char* key, int value);
int hash_get(struct HashTable* table, const char* key, int* found);
int hash_remove(struct HashTable* table, const char* key);
int hash_contains(struct HashTable* table, const char* key);
size_t hash_size(struct HashTable* table);
void destroy_hash_table(struct HashTable* table);

#endif // CHALLENGE_H

