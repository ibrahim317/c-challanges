# 002 - String Reverse

## Description

This challenge focuses on string manipulation and in-place array modification. You'll implement a function that reverses a string in-place using pointer arithmetic and character swapping.

## Requirements

Implement the `string_reverse()` function that:
- Takes a null-terminated string and reverses it in-place
- Uses pointer arithmetic and character swapping
- Handles edge cases like empty strings or null pointers
- Does not use any temporary arrays or string functions

## Function Signatures

```c
void string_reverse(char* str);
```

## Examples

```c
char text[] = "hello";
string_reverse(text);
// text is now "olleh"

char word[] = "racecar";
string_reverse(word);
// word is now "racecar" (palindrome)

char empty[] = "";
string_reverse(empty);
// empty remains ""
```

## Constraints

- You must modify the string in-place (no additional memory allocation)
- Use pointer arithmetic and character swapping
- Handle null pointers gracefully (do nothing)
- Do not use library functions like `strlen()` or `strrev()`
- The string must remain null-terminated after reversal

## Testing

Run the tests with:
```bash
make test
```

## Hints

- Use two pointers: one at the beginning, one at the end
- Swap characters and move pointers toward the center
- Calculate string length using pointer arithmetic
- Remember to handle the null terminator properly
- Be careful with empty strings and single characters

## Learning Objectives

- Understanding string manipulation in C
- Working with pointers for bidirectional iteration
- Implementing in-place algorithms
- Character swapping techniques
- Handling null-terminated strings

This challenge teaches fundamental string manipulation skills that are essential for more complex text processing tasks.

