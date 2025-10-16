# Contributing to C Challenges

Thank you for your interest in contributing to C Challenges! This document provides guidelines for contributing to the project.

## How to Contribute

### Reporting Issues

- Use the GitHub issue tracker to report bugs
- Provide a clear description of the problem
- Include steps to reproduce if applicable
- Mention your operating system and compiler version

### Suggesting New Challenges

We welcome new challenge ideas! When suggesting a challenge:

1. Describe the concept and learning objectives
2. Specify the difficulty level (warm-up, easy, medium, hard, extreme)
3. Explain what C concepts it teaches
4. Provide example use cases

### Submitting Pull Requests

1. Fork the repository
2. Create a new branch for your feature: `git checkout -b feature/new-challenge`
3. Follow the existing challenge structure
4. Ensure all tests pass: `make test`
5. Write clear commit messages following conventional commits
6. Submit a pull request with a detailed description

## Challenge Structure

Each challenge should follow this structure:

```
challenges/<difficulty>/<number>-<name>/
├── README.md        # Challenge description
├── challenge.h      # Function signatures
├── test_challenge.c # CMocka test suite
└── Makefile         # Build configuration
```

### README.md Format

- **Description**: Clear explanation of the challenge
- **Requirements**: What needs to be implemented
- **Examples**: Usage examples with expected output
- **Constraints**: Rules and limitations
- **Hints**: Helpful tips without giving away the solution
- **Learning Objectives**: What concepts are being taught

### Test Requirements

- Use CMocka testing framework
- Cover normal cases, edge cases, and error conditions
- Test memory safety (no leaks)
- Include null pointer checks
- Test boundary conditions

### Code Style

- Follow C11 standard
- Use meaningful variable names
- Add comments for complex logic
- Keep functions focused and small
- Use proper error handling

## Difficulty Levels

### Warm-up
- Introduction to the challenge format
- Basic C concepts
- Simple implementations

### Easy
- Basic pointers and arrays
- Simple memory management
- String manipulation
- Basic data structures

### Medium
- Dynamic memory management
- Complex data structures
- Function pointers
- Multi-file programs

### Hard
- Concurrent programming
- Custom memory allocators
- Generic programming
- System programming

### Extreme
- Lock-free data structures
- Advanced system programming
- Performance optimization
- Compiler-specific features

## Testing Guidelines

Before submitting:

1. Test on multiple compilers (GCC, Clang)
2. Run with Valgrind to check for memory issues
3. Ensure clean compilation with all warnings enabled
4. Test on both 32-bit and 64-bit systems if applicable
5. Verify documentation is clear and complete

## Code Review Process

1. Maintainers will review your pull request
2. Feedback will be provided for improvements
3. Once approved, your contribution will be merged
4. You'll be added to the contributors list

## Getting Help

- Open an issue for questions
- Join discussions in pull requests
- Check existing challenges for examples

## License

By contributing, you agree that your contributions will be licensed under the MIT License.

## Recognition

Contributors will be acknowledged in:
- The README.md file
- The project's contributors page
- Release notes

Thank you for helping make C Challenges better!

