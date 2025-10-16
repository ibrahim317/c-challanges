# 003 - Hash Table

## Description

This challenge introduces hash tables and collision handling. You'll implement a hash table using separate chaining (linked lists) for collision resolution.

## Requirements

Implement the following functions for a hash table:

### Data Structure

```c
#define HASH_TABLE_SIZE 101

struct HashNode {
    char* key;
    int value;
    struct HashNode* next;
};

struct HashTable {
    struct HashNode* buckets[HASH_TABLE_SIZE];
    size_t size;
};
```

### Functions to Implement

```c
// Create a new hash table
struct HashTable* create_hash_table(void);

// Insert or update a key-value pair
int hash_put(struct HashTable* table, const char* key, int value);

// Get value for a key
int hash_get(struct HashTable* table, const char* key, int* found);

// Remove a key-value pair
int hash_remove(struct HashTable* table, const char* key);

// Check if key exists
int hash_contains(struct HashTable* table, const char* key);

// Get number of entries
size_t hash_size(struct HashTable* table);

// Free all memory
void destroy_hash_table(struct HashTable* table);
```

## Examples

```c
struct HashTable* table = create_hash_table();
hash_put(table, "name", 100);
hash_put(table, "age", 25);

int found;
int value = hash_get(table, "name", &found);
// value = 100, found = 1

hash_remove(table, "age");
assert(hash_contains(table, "age") == 0);

destroy_hash_table(table);
```

## Constraints

- Use separate chaining for collision handling
- Implement your own hash function
- Handle string keys properly (copy them)
- Free all allocated memory
- Handle null pointers gracefully

## Testing

```bash
make test
```

## Hints

- Use a simple hash function like djb2 or sdbm
- Remember to allocate and copy string keys
- Use linked lists for collision chains
- Update operations should replace existing values

## Learning Objectives

- Understanding hash tables and hash functions
- Collision resolution strategies
- String manipulation and memory management
- Linked list integration
- Key-value data structures

