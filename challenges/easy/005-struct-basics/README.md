# 005 - Struct Basics

## Description

This challenge introduces basic struct manipulation and initialization. You'll implement a function that creates and initializes a simple struct representing a 2D point with x and y coordinates.

## Requirements

Implement the `create_point()` function that:
- Allocates memory for a new Point struct
- Initializes the struct with the provided x and y coordinates
- Returns a pointer to the newly created struct
- Handles memory allocation failures gracefully

## Data Structure

```c
struct Point {
    int x;
    int y;
};
```

## Function Signatures

```c
struct Point* create_point(int x, int y);
```

## Examples

```c
struct Point* p1 = create_point(10, 20);
// Creates a point with x=10, y=20

struct Point* p2 = create_point(0, 0);
// Creates a point at origin (0, 0)

struct Point* p3 = create_point(-5, 15);
// Creates a point with x=-5, y=15
```

## Constraints

- You must allocate memory using `malloc()`
- The function should return NULL if memory allocation fails
- The struct should be properly initialized with the provided values
- You must handle edge cases like memory allocation failure

## Testing

Run the tests with:
```bash
make test
```

## Hints

- Use `malloc()` to allocate memory for the struct
- Use `sizeof(struct Point)` to get the correct size
- Check if `malloc()` returns NULL (allocation failure)
- Initialize both x and y fields of the struct
- Remember to free memory in your test cases

## Learning Objectives

- Understanding struct creation and initialization
- Working with dynamic memory allocation for structs
- Memory management for custom data types
- Error handling for allocation failures
- Introduction to basic data structures

This challenge builds the foundation for more complex data structures and object-oriented programming concepts in C.

