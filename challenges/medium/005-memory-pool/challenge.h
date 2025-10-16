#ifndef CHALLENGE_H
#define CHALLENGE_H

#include <stddef.h>

struct MemoryPool {
    void* memory;
    size_t block_size;
    size_t num_blocks;
    void** free_list;
    size_t free_count;
};

struct MemoryPool* create_pool(size_t block_size, size_t num_blocks);
void* pool_alloc(struct MemoryPool* pool);
void pool_free(struct MemoryPool* pool, void* ptr);
size_t pool_available(struct MemoryPool* pool);
void destroy_pool(struct MemoryPool* pool);

#endif // CHALLENGE_H

