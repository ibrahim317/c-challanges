# C Challenges

A collection of C programming challenges designed to help you master C concepts. Each challenge focuses on real-world programming skills including memory management, data structures, concurrency, and system programming.

## 🎯 Difficulty Levels

- **Warm-up**: Introduction to challenge structure
- **Easy**: Basic pointers, arrays, strings, and simple structs
- **Medium**: Dynamic memory, data structures, function pointers
- **Hard**: Concurrency, custom memory management, generic programming
- **Extreme**: Lock-free data structures, advanced system programming

## 🚀 Quick Start

### Prerequisites

- GCC compiler
- CMake (version 3.10 or higher)
- CMocka testing framework

### Installation

1. Clone this repository:
```bash
git clone https://github.com/your-username/advanced-c-challenges.git
cd advanced-c-challenges
```

2. Install dependencies:
```bash
# Ubuntu/Debian
sudo apt-get install cmocka-dev cmake

# macOS
brew install cmocka cmake

# Or build CMocka from source
git clone https://gitlab.com/cmocka/cmocka.git
cd cmocka && mkdir build && cd build
cmake .. && make && sudo make install
```

3. Run all tests:
```bash
make test
```

### Working on Challenges

1. Navigate to any challenge directory:
```bash
cd challenges/easy/001-array-sum
```

2. Read the challenge description:
```bash
cat README.md
```

3. Implement the functions in a new file (e.g., `solution.c`):
```c
#include "challenge.h"

int array_sum(int* arr, size_t size) {
    // Your implementation here
    return 0;
}
```

4. Build and test:
```bash
make test
```

## 📁 Project Structure

```
advanced_c/
├── challenges/
│   ├── warm-up/           # 1 challenge
│   ├── easy/             # 5 challenges
│   ├── medium/           # 5 challenges
│   ├── hard/             # 4 challenges
│   └── extreme/          # 3 challenges
├── scripts/              # Utility scripts
├── Makefile              # Root build system
└── README.md             # This file
```

## 🧪 Testing

Each challenge includes comprehensive CMocka tests that verify:
- Correct functionality
- Memory safety
- Edge cases
- Error handling

Run tests with:
```bash
make test              # All challenges
make test-easy         # Easy challenges only
make test-medium       # Medium challenges only
make test-hard         # Hard challenges only
make test-extreme      # Extreme challenges only
```

## 📚 Challenge Topics

### Easy
- Pointer arithmetic and dereferencing
- Array manipulation
- String operations
- Basic memory allocation
- Simple data structures

### Medium
- Dynamic memory management
- Complex data structures (trees, hash tables)
- Function pointers and callbacks
- Memory pools
- Generic programming basics

### Hard
- Thread-safe programming
- Custom memory allocators
- Generic containers
- Signal handling
- System programming

### Extreme
- Lock-free data structures
- Memory debugging tools
- Coroutines and fibers
- Compiler features
- Low-level optimization

## 🤝 Contributing

1. Fork the repository
2. Create a feature branch: `git checkout -b feature/new-challenge`
3. Add your challenge following the existing structure
4. Ensure all tests pass: `make test`
5. Submit a pull request

### Adding New Challenges

1. Create a new directory in the appropriate difficulty folder
2. Add `README.md` with challenge description
3. Create `challenge.h` with function signatures
4. Write `test_challenge.c` with CMocka tests
5. Add a `Makefile` for the challenge
6. Update the root `Makefile` to include your challenge

## 📖 Resources

- [C Programming Language](https://en.wikipedia.org/wiki/The_C_Programming_Language)
- [Advanced Programming in the UNIX Environment](https://www.apue.com/)
- [Expert C Programming](https://www.amazon.com/Expert-Programming-Peter-van-Linden/dp/0131774298)
- [CMocka Documentation](https://api.cmocka.org/)

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## ⭐ Star History

[![Star History Chart](https://api.star-history.com/svg?repos=your-username/advanced-c-challenges&type=Date)](https://star-history.com/#your-username/advanced-c-challenges&Date)

---