# 003 - Generic List

## Description

Implement a generic linked list using void pointers that can store any data type. This challenge teaches type-generic programming in C.

## Requirements

### Data Structure

```c
struct GenericNode {
    void* data;
    size_t data_size;
    struct GenericNode* next;
};

struct GenericList {
    struct GenericNode* head;
    size_t size;
};
```

### Functions

```c
// Create a generic list
struct GenericList* create_generic_list(void);

// Add element at front (copies data)
int list_push_front(struct GenericList* list, void* data, size_t data_size);

// Remove and return front element
void* list_pop_front(struct GenericList* list, size_t* data_size);

// Get element at index
void* list_get(struct GenericList* list, size_t index, size_t* data_size);

// Apply function to each element
void list_foreach(struct GenericList* list, void (*func)(void*, size_t));

// Get list size
size_t list_size(struct GenericList* list);

// Destroy list and free all memory
void destroy_generic_list(struct GenericList* list);
```

## Examples

```c
struct GenericList* list = create_generic_list();

int x = 42;
list_push_front(list, &x, sizeof(int));

double y = 3.14;
list_push_front(list, &y, sizeof(double));

size_t size;
void* data = list_pop_front(list, &size);
// data points to a copy of y

destroy_generic_list(list);
```

## Constraints

- Store copies of data, not pointers
- Track data size for each element
- Properly manage memory
- Support any data type

## Learning Objectives

- Generic programming with void pointers
- Type-agnostic data structures
- Memory copying and management
- Function pointers for callbacks

