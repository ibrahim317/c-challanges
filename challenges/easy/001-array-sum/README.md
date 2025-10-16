# 001 - Array Sum

## Description

This challenge focuses on basic pointer arithmetic and array manipulation in C. You'll implement a function that calculates the sum of all elements in an integer array using pointers.

## Requirements

Implement the `array_sum()` function that:
- Takes an array of integers and its size as parameters
- Returns the sum of all elements in the array
- Uses pointer arithmetic (no array indexing with `[]`)
- Handles edge cases like empty arrays or null pointers

## Function Signatures

```c
int array_sum(int* arr, size_t size);
```

## Examples

```c
int numbers[] = {1, 2, 3, 4, 5};
int result = array_sum(numbers, 5);
// Returns: 15

int empty[] = {};
int result2 = array_sum(empty, 0);
// Returns: 0

int single[] = {42};
int result3 = array_sum(single, 1);
// Returns: 42
```

## Constraints

- You must use pointer arithmetic instead of array indexing
- Handle the case where `arr` is `NULL` (return 0)
- Handle the case where `size` is 0 (return 0)
- The function should be efficient and not modify the input array

## Testing

Run the tests with:
```bash
make test
```

## Hints

- Use pointer arithmetic: `*(arr + i)` instead of `arr[i]`
- Increment pointers: `arr++` to move to the next element
- Remember that `size_t` is an unsigned integer type
- Consider what happens when you dereference a null pointer

## Learning Objectives

- Understanding pointer arithmetic
- Working with arrays through pointers
- Handling edge cases and null pointers
- Basic input validation
- Efficient iteration through arrays

This challenge builds the foundation for more complex pointer manipulation in later challenges.

