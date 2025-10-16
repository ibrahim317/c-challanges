# Quick Start Guide

Get started with C Challenges in 5 minutes!

## Installation

### 1. Install Dependencies

**Ubuntu/Debian:**
```bash
sudo apt-get update
sudo apt-get install build-essential cmocka-dev cmake valgrind
```

**macOS:**
```bash
brew install cmocka cmake valgrind
```

**Fedora/RHEL:**
```bash
sudo dnf install gcc make cmocka-devel cmake valgrind
```

### 2. Clone the Repository

```bash
git clone https://github.com/ibrahim317/c-challenges.git
cd c-challenges
```

### 3. Verify Installation

```bash
make help
```

## Your First Challenge

### Step 1: Choose a Challenge

Start with the warm-up challenge to understand the format:

```bash
cd challenges/warm-up/001-hello-world
cat README.md
```

### Step 2: Read the Challenge

The README explains:
- What you need to implement
- Function signatures
- Examples
- Constraints
- Hints

### Step 3: Create Your Solution

```bash
# Create a solution file
touch solution.c
```

Edit `solution.c` and implement the required functions:

```c
#include "challenge.h"
#include <stdio.h>

int hello_world(void) {
    return printf("Hello, World!\n");
}
```

### Step 4: Test Your Solution

```bash
make test
```

If all tests pass, you'll see:
```
🧪 Running Hello World Challenge Tests...
✅ All tests passed!
```

### Step 5: Check for Memory Leaks

```bash
make test-valgrind
```

## Challenge Progression

Follow this recommended path:

1. **Start Here:** `warm-up/001-hello-world`
2. **Easy Challenges:** Build foundational skills
   - `easy/001-array-sum` - Pointer arithmetic
   - `easy/002-string-reverse` - String manipulation
   - `easy/003-linked-list-create` - Dynamic memory
   - `easy/004-swap-pointers` - Pointer manipulation
   - `easy/005-struct-basics` - Struct creation

3. **Medium Challenges:** Complex data structures
   - `medium/001-dynamic-array` - Resizable arrays
   - `medium/002-binary-tree` - Tree operations
   - `medium/003-hash-table` - Hash tables
   - `medium/004-function-pointers` - Callbacks
   - `medium/005-memory-pool` - Custom allocation

4. **Hard Challenges:** System programming
   - `hard/001-thread-safe-queue` - Concurrency
   - `hard/002-custom-allocator` - Memory management
   - `hard/003-generic-list` - Generic programming
   - `hard/004-signal-handler` - Signal handling

5. **Extreme Challenges:** Advanced topics
   - `extreme/001-lock-free-stack` - Lock-free programming
   - `extreme/002-memory-debugger` - Debugging tools
   - `extreme/003-coroutines` - Context switching

## Tips for Success

### Reading Test Files

The test files (`test_challenge.c`) show exactly what your implementation should do:

```c
static void test_array_sum_basic(void **state) {
    int arr[] = {1, 2, 3, 4, 5};
    int result = array_sum(arr, 5);
    assert_int_equal(result, 15);  // Expected result is 15
}
```

### Common Errors

1. **Compilation Errors:**
   ```
   solution.c: No such file or directory
   ```
   **Solution:** Create `solution.c` in the challenge directory

2. **Linking Errors:**
   ```
   undefined reference to `function_name`
   ```
   **Solution:** Make sure you implemented all required functions

3. **Memory Leaks:**
   ```
   Valgrind: definitely lost: X bytes
   ```
   **Solution:** Free all allocated memory

### Getting Help

- Read the hints in the challenge README
- Look at the test file to understand requirements
- Check the challenge header file for function signatures
- Use `gdb` for debugging: `gdb ./test_challenge_name`

## Running All Tests

Test your progress across all challenges:

```bash
# From project root
make test           # Run all tests
make test-easy      # Test easy challenges only
make test-medium    # Test medium challenges only
make test-hard      # Test hard challenges only
make test-extreme   # Test extreme challenges only
```

## Working with Multiple Challenges

Use the playground generator script:

```bash
# Generate all challenges
./scripts/generate.sh --all

# Generate specific difficulty
./scripts/generate.sh --difficulty easy

# Generate specific challenge
./scripts/generate.sh --challenge 001-array-sum

# Keep your existing solutions
./scripts/generate.sh --all --keep
```

## Next Steps

1. Complete all easy challenges
2. Review your solutions for optimization
3. Move to medium challenges
4. Contribute your own challenges!

## Resources

- [C Programming Language](https://en.wikipedia.org/wiki/The_C_Programming_Language)
- [CMocka Documentation](https://api.cmocka.org/)
- [Valgrind User Manual](https://valgrind.org/docs/manual/manual.html)
- [GDB Documentation](https://www.gnu.org/software/gdb/documentation/)

## Need Help?

- Open an issue on GitHub
- Check the CONTRIBUTING.md file
- Review the main README.md

Happy Coding! 🚀

