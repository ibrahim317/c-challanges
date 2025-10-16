# 003 - Linked List Create

## Description

This challenge introduces basic dynamic memory allocation and simple data structure creation. You'll implement a function that creates a new linked list node and initializes it with the provided data.

## Requirements

Implement the `create_node()` function that:
- Allocates memory for a new linked list node
- Initializes the node with the provided integer value
- Sets the next pointer to NULL
- Returns a pointer to the newly created node
- Handles memory allocation failures gracefully

## Data Structure

```c
struct Node {
    int data;
    struct Node* next;
};
```

## Function Signatures

```c
struct Node* create_node(int data);
```

## Examples

```c
struct Node* node1 = create_node(42);
// Creates a node with data=42, next=NULL

struct Node* node2 = create_node(100);
// Creates a node with data=100, next=NULL

struct Node* node3 = create_node(-5);
// Creates a node with data=-5, next=NULL
```

## Constraints

- You must allocate memory using `malloc()`
- The function should return NULL if memory allocation fails
- Each node should be properly initialized
- You must handle edge cases like memory allocation failure

## Testing

Run the tests with:
```bash
make test
```

## Hints

- Use `malloc()` to allocate memory for the node
- Use `sizeof(struct Node)` to get the correct size
- Check if `malloc()` returns NULL (allocation failure)
- Initialize all fields of the struct
- Remember to free memory in your test cases

## Learning Objectives

- Understanding dynamic memory allocation
- Working with structs and pointers
- Memory management basics
- Error handling for allocation failures
- Introduction to linked data structures

This challenge builds the foundation for more complex dynamic data structures in later challenges.

