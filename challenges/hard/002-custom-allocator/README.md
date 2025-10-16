# 002 - Custom Allocator

## Description

This challenge focuses on implementing custom memory allocation functions similar to malloc and free. You'll learn about memory management at a low level.

## Requirements

Implement custom memory allocator functions:

### Functions

```c
// Initialize the allocator with a memory arena
void allocator_init(size_t arena_size);

// Allocate memory
void* my_malloc(size_t size);

// Free memory
void my_free(void* ptr);

// Reallocate memory
void* my_realloc(void* ptr, size_t new_size);

// Get total allocated bytes
size_t get_allocated_bytes(void);

// Clean up the allocator
void allocator_destroy(void);
```

## Examples

```c
allocator_init(4096);

void* ptr1 = my_malloc(100);
void* ptr2 = my_malloc(200);

my_free(ptr1);

ptr2 = my_realloc(ptr2, 400);

allocator_destroy();
```

## Constraints

- Manage a pre-allocated memory arena
- Track allocated and free blocks
- Handle fragmentation
- Implement first-fit or best-fit strategy
- Prevent memory leaks
- Handle alignment requirements

## Testing

```bash
make test
```

## Hints

- Use a free list to track available blocks
- Store metadata (size) before each block
- Coalesce adjacent free blocks
- Handle alignment (8 or 16 bytes)
- Consider using a header struct for each block

## Learning Objectives

- Understanding malloc/free internals
- Memory block management
- Fragmentation and coalescing
- Metadata management
- Custom allocator design

