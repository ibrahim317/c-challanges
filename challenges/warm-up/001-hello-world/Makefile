# Challenge Makefile for 001-hello-world
# This makefile builds and tests the hello world challenge

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g -O2
LDFLAGS = -L/usr/local/lib -lcmocka -lpthread -lm -Wl,-rpath=/usr/local/lib

# Target executable
TARGET = test_hello_world

# Source files (user should implement solution.c)
SOURCES = test_challenge.c
SOLUTION = solution.c

.PHONY: all test clean test-valgrind

# Default target
all: $(TARGET)

# Build the test executable
$(TARGET): $(SOURCES) $(SOLUTION)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES) $(SOLUTION) $(LDFLAGS)

# Run tests
test: $(TARGET)
	@echo "🧪 Running Hello World Challenge Tests..."
	@./$(TARGET)
	@echo "✅ All tests passed!"

# Run tests with valgrind (memory checking)
test-valgrind: $(TARGET)
	@echo "🔍 Running tests with Valgrind..."
	@valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TARGET)

# Clean build artifacts
clean:
	@echo "🧹 Cleaning build artifacts..."
	@rm -f $(TARGET) *.o
	@echo "✅ Clean complete!"

# Help target
help:
	@echo "Available targets:"
	@echo "  all         - Build the test executable"
	@echo "  test        - Run the tests"
	@echo "  test-valgrind - Run tests with memory checking"
	@echo "  clean       - Clean build artifacts"
	@echo "  help        - Show this help"
	@echo ""
	@echo "To solve this challenge:"
	@echo "1. Create a file called 'solution.c'"
	@echo "2. Implement the hello_world() function"
	@echo "3. Run 'make test' to verify your solution"

