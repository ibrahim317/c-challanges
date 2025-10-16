<!-- 367d4d60-cf47-4dc1-9dcc-207c7b2d7849 592df773-c462-4d8f-9583-d03aae7f5176 -->
# C Challenges Repository

## Project Structure

```
advanced_c/
├── README.md                    # Main project readme with overview and instructions
├── Makefile                     # Root makefile to run all tests
├── scripts/
│   └── generate.sh              # Script to help users start challenges locally
├── challenges/
│   ├── warm-up/
│   │   └── 001-hello-world/
│   ├── easy/
│   │   ├── 001-array-sum/
│   │   ├── 002-string-reverse/
│   │   ├── 003-linked-list-create/
│   │   ├── 004-swap-pointers/
│   │   └── 005-struct-basics/
│   ├── medium/
│   │   ├── 001-dynamic-array/
│   │   ├── 002-binary-tree/
│   │   ├── 003-hash-table/
│   │   ├── 004-function-pointers/
│   │   └── 005-memory-pool/
│   ├── hard/
│   │   ├── 001-thread-safe-queue/
│   │   ├── 002-custom-allocator/
│   │   ├── 003-generic-list/
│   │   └── 004-signal-handler/
│   └── extreme/
│       ├── 001-lock-free-stack/
│       ├── 002-memory-debugger/
│       └── 003-coroutines/
└── .gitignore
```

## Challenge Structure

Each challenge directory contains:

- `README.md` - Challenge description, requirements, and examples
- `challenge.h` - Header file with function signatures to implement
- `test_challenge.c` - CMocka test suite
- `Makefile` - Build and test automation

## Implementation Steps

### 1. Repository Setup

- Create root README.md with project overview, setup instructions, and contribution guidelines
- Create .gitignore for C projects (*.o, *.out, build artifacts)
- Create root Makefile that can run all tests across all difficulty levels
- Create scripts/generate.sh for local playground generation

### 2. Warm-up Challenges (1 challenge)

Create a simple "Hello World" style challenge to familiarize users with the structure

### 3. Easy Challenges (5 challenges)

Focus on: basic pointers, arrays, strings, simple structs, basic memory allocation

- Array sum with pointers
- String reversal in-place
- Linked list node creation
- Pointer swapping
- Struct initialization and access

### 4. Medium Challenges (5 challenges)

Focus on: dynamic memory, data structures, function pointers, complex structs

- Dynamic array implementation (resize, append, remove)
- Binary tree operations (insert, search, traverse)
- Hash table with collision handling
- Callback functions and function pointers
- Memory pool allocator

### 5. Hard Challenges (4 challenges)

Focus on: concurrency, custom memory management, generic programming, system calls

- Thread-safe queue with mutexes
- Custom memory allocator (malloc/free)
- Generic linked list using void pointers
- Signal handler implementation

### 6. Extreme Challenges (3 challenges)

Focus on: lock-free data structures, advanced system programming, compiler features

- Lock-free stack using atomics
- Memory leak debugger with function interposition
- Stackful coroutines implementation

## Testing Strategy

- Each challenge uses CMocka framework for unit testing
- Tests cover edge cases, memory safety, and correct implementation
- Makefile targets: `make test`, `make clean`, `make all`
- Tests check for memory leaks using valgrind-compatible patterns

## Key Features

- Progressive difficulty curve from basic pointers to lock-free concurrent data structures
- Comprehensive coverage of C topics
- Real-world applicable skills (memory management, data structures, concurrency)
- Automated testing with clear pass/fail feedback
- Each challenge is self-contained and can be solved independently

### To-dos

- [ ] Create project directory structure and root files (README, Makefile, .gitignore, scripts)
- [ ] Implement warm-up challenge (hello-world)
- [ ] Create 5 easy challenges with descriptions, headers, and CMocka tests
- [ ] Create 5 medium challenges with descriptions, headers, and CMocka tests
- [ ] Create 4 hard challenges with descriptions, headers, and CMocka tests
- [ ] Create 3 extreme challenges with descriptions, headers, and CMocka tests