#ifndef CHALLENGE_H
#define CHALLENGE_H

#include <stddef.h>

void allocator_init(size_t arena_size);
void* my_malloc(size_t size);
void my_free(void* ptr);
void* my_realloc(void* ptr, size_t new_size);
size_t get_allocated_bytes(void);
void allocator_destroy(void);

#endif // CHALLENGE_H

