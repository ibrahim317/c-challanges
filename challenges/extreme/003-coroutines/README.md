# 003 - Coroutines

## Description

Implement stackful coroutines with context switching. This is one of the most C programming challenges, requiring deep understanding of stack management and execution context.

## Requirements

### Data Structure

```c
struct Coroutine {
    void* stack;
    size_t stack_size;
    void* context;  // Platform-specific context
    int status;     // Running, suspended, finished
    void (*func)(void*);
    void* arg;
};
```

### Functions

```c
// Create a new coroutine
struct Coroutine* coroutine_create(void (*func)(void*), void* arg, size_t stack_size);

// Resume a coroutine
int coroutine_resume(struct Coroutine* co);

// Yield from current coroutine
void coroutine_yield(void);

// Get current coroutine status
int coroutine_status(struct Coroutine* co);

// Check if coroutine is finished
int coroutine_is_finished(struct Coroutine* co);

// Destroy a coroutine
void coroutine_destroy(struct Coroutine* co);
```

## Examples

```c
void my_coroutine(void* arg) {
    for (int i = 0; i < 5; i++) {
        printf("Coroutine: %d\n", i);
        coroutine_yield();
    }
}

struct Coroutine* co = coroutine_create(my_coroutine, NULL, 4096);

while (!coroutine_is_finished(co)) {
    coroutine_resume(co);
    printf("Main: resumed\n");
}

coroutine_destroy(co);
```

## Constraints

- Allocate separate stack for each coroutine
- Implement context switching
- Handle yield and resume properly
- Properly clean up resources
- Support multiple coroutines

## Testing

```bash
make test
```

## Hints

- Use `ucontext.h` functions (getcontext, makecontext, swapcontext)
- Or use setjmp/longjmp for simpler implementation
- Allocate stack with `mmap` or `malloc`
- Be careful with stack direction
- Test stack overflow protection

## Learning Objectives

- Context switching mechanisms
- Stack management
- Coroutine implementation
- Execution state preservation
- Control flow

