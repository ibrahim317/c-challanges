# 004 - Swap Pointers

## Description

This challenge focuses on understanding pointer manipulation and the difference between swapping pointer values and swapping the data they point to. You'll implement a function that swaps the values that two integer pointers point to.

## Requirements

Implement the `swap_pointers()` function that:
- Takes two pointers to integers
- Swaps the values that the pointers point to (not the pointers themselves)
- Handles edge cases like null pointers
- Uses temporary variable for swapping

## Function Signatures

```c
void swap_pointers(int* a, int* b);
```

## Examples

```c
int x = 10;
int y = 20;
swap_pointers(&x, &y);
// x is now 20, y is now 10

int a = 100;
int b = 200;
swap_pointers(&a, &b);
// a is now 200, b is now 100
```

## Constraints

- You must swap the values, not the pointers themselves
- Use a temporary variable for the swap operation
- Handle null pointers gracefully (do nothing if either pointer is null)
- The function should work with any integer values

## Testing

Run the tests with:
```bash
make test
```

## Hints

- Use a temporary integer variable to store one value during the swap
- Dereference pointers to access the values they point to
- Remember that you're swapping values, not pointer addresses
- Consider what happens when both pointers point to the same memory location

## Learning Objectives

- Understanding pointer dereferencing
- Working with pointer parameters
- Implementing value swapping through pointers
- Handling null pointer edge cases
- Understanding the difference between pointer addresses and pointed-to values

This challenge reinforces fundamental pointer concepts that are crucial for C programming.

