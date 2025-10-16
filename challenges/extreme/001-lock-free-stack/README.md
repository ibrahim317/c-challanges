# 001 - Lock-Free Stack

## Description

Implement a lock-free stack using atomic operations. This is one of the most challenging concurrent data structures, requiring deep understanding of memory ordering and the ABA problem.

## Requirements

### Data Structure

```c
struct LFNode {
    void* data;
    struct LFNode* next;
};

struct LockFreeStack {
    _Atomic(struct LFNode*) head;
    _Atomic(size_t) size;
};
```

### Functions

```c
// Create a lock-free stack
struct LockFreeStack* create_lf_stack(void);

// Push an element (lock-free)
int lf_push(struct LockFreeStack* stack, void* data);

// Pop an element (lock-free)
void* lf_pop(struct LockFreeStack* stack);

// Get size
size_t lf_size(struct LockFreeStack* stack);

// Check if empty
int lf_is_empty(struct LockFreeStack* stack);

// Destroy stack
void destroy_lf_stack(struct LockFreeStack* stack);
```

## Examples

```c
struct LockFreeStack* stack = create_lf_stack();

// Thread 1
lf_push(stack, data1);

// Thread 2
void* data = lf_pop(stack);

destroy_lf_stack(stack);
```

## Constraints

- Use C11 atomic operations
- No locks or mutexes allowed
- Handle ABA problem
- Memory ordering considerations
- Thread-safe without blocking

## Testing

```bash
make test
```

## Hints

- Use `_Atomic` keyword and `<stdatomic.h>`
- Use `atomic_compare_exchange_weak` for CAS
- Consider memory_order semantics
- Be aware of the ABA problem
- Test with multiple threads

## Learning Objectives

- Lock-free programming
- Atomic operations and CAS
- Memory ordering semantics
- ABA problem understanding
- Lock-free data structure design

