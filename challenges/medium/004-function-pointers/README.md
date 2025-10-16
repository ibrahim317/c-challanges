# 004 - Function Pointers

## Description

This challenge introduces function pointers and callback mechanisms. You'll implement a generic sorting function and array operations that use callback functions.

## Requirements

Implement the following functions that use function pointers:

### Function Signatures

```c
// Comparison function type
typedef int (*compare_fn)(int a, int b);

// Callback function type
typedef void (*foreach_fn)(int value, int index);

// Generic sort using comparison function
void sort_array(int* arr, size_t size, compare_fn comparator);

// Apply function to each element
void foreach(int* arr, size_t size, foreach_fn callback);

// Filter array elements
int* filter(int* arr, size_t size, int (*predicate)(int), size_t* out_size);

// Map array elements
int* map(int* arr, size_t size, int (*transform)(int));
```

## Examples

```c
int ascending(int a, int b) { return a - b; }
int descending(int a, int b) { return b - a; }

int arr[] = {5, 2, 8, 1, 9};
sort_array(arr, 5, ascending);
// arr is now [1, 2, 5, 8, 9]

sort_array(arr, 5, descending);
// arr is now [9, 8, 5, 2, 1]
```

## Constraints

- Implement bubble sort or insertion sort for simplicity
- Handle null pointer parameters
- Properly allocate memory for filter and map results
- Ensure callbacks are executed correctly

## Testing

```bash
make test
```

## Hints

- Function pointers are called like regular functions
- typedef makes function pointer types more readable
- Remember to free allocated memory in tests
- Handle null callbacks gracefully

## Learning Objectives

- Understanding function pointers
- Implementing callback mechanisms
- Generic programming in C
- Higher-order functions
- Type definitions and aliases

