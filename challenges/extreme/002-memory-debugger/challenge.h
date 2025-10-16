#ifndef CHALLENGE_H
#define CHALLENGE_H

#include <stddef.h>

void debug_init(void);
void* debug_malloc(size_t size, const char* file, int line);
void debug_free(void* ptr, const char* file, int line);
void debug_print_allocations(void);
int debug_check_leaks(void);
size_t debug_get_allocated_bytes(void);
size_t debug_get_allocation_count(void);
void debug_shutdown(void);

#endif // CHALLENGE_H

