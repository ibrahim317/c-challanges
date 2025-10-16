# 001 - Hello World

## Description

Welcome to your first C challenge! This is a simple warm-up to get you familiar with the challenge structure and testing framework.

Your task is to implement a function that prints "Hello, World!" to the standard output and returns the number of characters printed.

## Requirements

Implement the `hello_world()` function that:
- Prints "Hello, World!" to stdout (including the newline character)
- Returns the number of characters printed (including the newline)

## Function Signature

```c
int hello_world(void);
```

## Examples

```c
int result = hello_world();
// Output: Hello, World!
// Returns: 13 (including newline)
```

## Constraints

- The output must be exactly "Hello, World!\n" (note the exclamation mark and newline)
- You must use the `printf` function from `<stdio.h>`
- The function should return the correct character count

## Testing

Run the tests with:
```bash
make test
```

## Hints

- Use `printf` to print the string
- Remember that `printf` returns the number of characters printed
- The string "Hello, World!\n" has 13 characters (including the newline)

## Learning Objectives

- Familiarity with basic C function structure
- Understanding of `printf` return value
- Introduction to the testing framework
- Basic understanding of character counting

This challenge serves as a gentle introduction to the format and testing approach used throughout this repository.

