# 001 - Thread-Safe Queue

## Description

This challenge introduces concurrent programming with mutexes and condition variables. You'll implement a thread-safe queue that can be safely accessed by multiple threads simultaneously.

## Requirements

Implement a thread-safe bounded queue:

### Data Structure

```c
struct ThreadSafeQueue {
    int* buffer;
    size_t capacity;
    size_t size;
    size_t head;
    size_t tail;
    pthread_mutex_t mutex;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
};
```

### Functions

```c
// Create a thread-safe queue with given capacity
struct ThreadSafeQueue* create_ts_queue(size_t capacity);

// Enqueue an item (blocks if queue is full)
int ts_enqueue(struct ThreadSafeQueue* queue, int value);

// Dequeue an item (blocks if queue is empty)
int ts_dequeue(struct ThreadSafeQueue* queue, int* value);

// Try to enqueue without blocking
int ts_try_enqueue(struct ThreadSafeQueue* queue, int value);

// Try to dequeue without blocking
int ts_try_dequeue(struct ThreadSafeQueue* queue, int* value);

// Get current size
size_t ts_size(struct ThreadSafeQueue* queue);

// Destroy the queue
void destroy_ts_queue(struct ThreadSafeQueue* queue);
```

## Examples

```c
struct ThreadSafeQueue* queue = create_ts_queue(10);

// Thread 1
ts_enqueue(queue, 42);

// Thread 2
int value;
ts_dequeue(queue, &value);  // value = 42

destroy_ts_queue(queue);
```

## Constraints

- Use pthread mutexes for synchronization
- Use condition variables for blocking operations
- Prevent race conditions
- Handle queue full/empty conditions
- Properly initialize and destroy pthread objects

## Testing

```bash
make test
```

## Hints

- Use `pthread_mutex_lock/unlock` for critical sections
- Use `pthread_cond_wait/signal` for blocking
- Circular buffer implementation recommended
- Remember to check return values from pthread functions
- Clean up all pthread resources in destructor

## Learning Objectives

- Thread synchronization with mutexes
- Condition variables for blocking
- Concurrent data structures
- Race condition prevention
- Producer-consumer pattern

