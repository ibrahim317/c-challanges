# Challenge Makefile for 004-function-pointers

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g -O2
LDFLAGS = -L/usr/local/lib -lcmocka -lpthread -lm -Wl,-rpath=/usr/local/lib

TARGET = test_function_pointers
SOURCES = test_challenge.c
SOLUTION = solution.c

.PHONY: all test clean test-valgrind

all: $(TARGET)

$(TARGET): $(SOURCES) $(SOLUTION)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES) $(SOLUTION) $(LDFLAGS)

test: $(TARGET)
	@echo "🧪 Running Function Pointers Challenge Tests..."
	@./$(TARGET)
	@echo "✅ All tests passed!"

test-valgrind: $(TARGET)
	@echo "🔍 Running tests with Valgrind..."
	@valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TARGET)

clean:
	@echo "🧹 Cleaning build artifacts..."
	@rm -f $(TARGET) *.o
	@echo "✅ Clean complete!"

