# 001 - Dynamic Array

## Description

This challenge introduces dynamic memory management and resizable data structures. You'll implement a dynamic array that can grow and shrink as needed, similar to C++'s std::vector or Java's ArrayList.

## Requirements

Implement the following functions for a dynamic array:

### Data Structure

```c
struct DynamicArray {
    int* data;
    size_t size;      // Current number of elements
    size_t capacity;  // Maximum number of elements before reallocation
};
```

### Functions to Implement

```c
// Create a new dynamic array with initial capacity
struct DynamicArray* create_dynamic_array(size_t initial_capacity);

// Add an element to the end of the array
int push_back(struct DynamicArray* arr, int value);

// Remove the last element from the array
int pop_back(struct DynamicArray* arr);

// Get element at specific index
int get_at(struct DynamicArray* arr, size_t index);

// Set element at specific index
int set_at(struct DynamicArray* arr, size_t index, int value);

// Get current size of the array
size_t get_size(struct DynamicArray* arr);

// Free all memory associated with the dynamic array
void destroy_dynamic_array(struct DynamicArray* arr);
```

## Examples

```c
struct DynamicArray* arr = create_dynamic_array(2);
push_back(arr, 10);
push_back(arr, 20);
push_back(arr, 30);  // Triggers resize
// Array now contains [10, 20, 30]

int value = get_at(arr, 1);  // Returns 20
set_at(arr, 1, 99);          // Array now [10, 99, 30]

int last = pop_back(arr);    // Returns 30, array now [10, 99]
destroy_dynamic_array(arr);
```

## Constraints

- When the array is full and a new element is added, double the capacity
- Handle memory allocation failures gracefully
- All functions should handle null pointer parameters
- Index bounds checking is required
- The array should start with the specified initial capacity

## Testing

Run the tests with:
```bash
make test
```

## Hints

- Use `malloc()` and `realloc()` for memory management
- Double the capacity when resizing (common practice)
- Check for null pointers and invalid indices
- Remember to update both `size` and `capacity` fields
- Use `free()` to deallocate memory

## Learning Objectives

- Understanding dynamic memory allocation and reallocation
- Implementing resizable data structures
- Memory management best practices
- Error handling for memory operations
- Understanding amortized time complexity

This challenge teaches fundamental concepts that are essential for implementing more complex data structures.

