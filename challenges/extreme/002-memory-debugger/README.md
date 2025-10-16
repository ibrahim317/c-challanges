# 002 - Memory Debugger

## Description

Implement a memory leak debugger using function interposition. This challenge teaches advanced techniques for tracking memory allocations and detecting leaks.

## Requirements

### Functions

```c
// Initialize the memory debugger
void debug_init(void);

// Wrapper for malloc that tracks allocations
void* debug_malloc(size_t size, const char* file, int line);

// Wrapper for free that tracks deallocations
void debug_free(void* ptr, const char* file, int line);

// Print all current allocations
void debug_print_allocations(void);

// Check for memory leaks
int debug_check_leaks(void);

// Get total bytes currently allocated
size_t debug_get_allocated_bytes(void);

// Get number of active allocations
size_t debug_get_allocation_count(void);

// Shutdown debugger
void debug_shutdown(void);
```

## Examples

```c
#define malloc(size) debug_malloc(size, __FILE__, __LINE__)
#define free(ptr) debug_free(ptr, __FILE__, __LINE__)

debug_init();

int* ptr = malloc(sizeof(int) * 100);
// Allocation tracked: test.c:42

free(ptr);
// Deallocation tracked

if (debug_check_leaks()) {
    printf("Memory leaks detected!\n");
    debug_print_allocations();
}

debug_shutdown();
```

## Constraints

- Track file name and line number for each allocation
- Detect memory leaks
- Track allocation sizes
- Handle double-free detection
- Provide detailed reports

## Testing

```bash
make test
```

## Hints

- Store allocation metadata in a hash table or linked list
- Use `__FILE__` and `__LINE__` macros
- Track both allocations and frees
- Consider using a wrapper structure
- Implement allocation ID system

## Learning Objectives

- Memory debugging techniques
- Function interposition
- Metadata tracking
- Leak detection algorithms
- Diagnostic tool implementation

