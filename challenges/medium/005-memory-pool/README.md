# 005 - Memory Pool

## Description

This challenge introduces custom memory management with memory pools. You'll implement a simple memory pool allocator that pre-allocates a block of memory and distributes it in fixed-size chunks.

## Requirements

Implement a memory pool allocator:

### Data Structure

```c
struct MemoryPool {
    void* memory;           // Pre-allocated memory block
    size_t block_size;      // Size of each block
    size_t num_blocks;      // Total number of blocks
    void** free_list;       // List of free blocks
    size_t free_count;      // Number of free blocks
};
```

### Functions

```c
// Create a memory pool
struct MemoryPool* create_pool(size_t block_size, size_t num_blocks);

// Allocate a block from the pool
void* pool_alloc(struct MemoryPool* pool);

// Free a block back to the pool
void pool_free(struct MemoryPool* pool, void* ptr);

// Get number of free blocks
size_t pool_available(struct MemoryPool* pool);

// Destroy the memory pool
void destroy_pool(struct MemoryPool* pool);
```

## Examples

```c
struct MemoryPool* pool = create_pool(64, 10);

void* block1 = pool_alloc(pool);
void* block2 = pool_alloc(pool);

assert(pool_available(pool) == 8);

pool_free(pool, block1);
assert(pool_available(pool) == 9);

destroy_pool(pool);
```

## Constraints

- All blocks must be the same size
- Track free blocks efficiently
- Handle pool exhaustion gracefully
- Prevent double-free
- Free all memory on destruction

## Testing

```bash
make test
```

## Hints

- Use a free list to track available blocks
- Pre-allocate one large memory block
- Divide it into fixed-size chunks
- Return NULL when pool is exhausted
- Use pointer arithmetic for block addressing

## Learning Objectives

- Custom memory management
- Memory pool design patterns
- Efficient allocation strategies
- Free list management
- Performance optimization through pooling

