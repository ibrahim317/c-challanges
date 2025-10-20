# Advanced C Challenges - Root Makefile
# This makefile runs all tests across all difficulty levels

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g -O2
LDFLAGS = -L/usr/local/lib -lcmocka -lpthread -lm -Wl,-rpath=/usr/local/lib

# Directories
CHALLENGES_DIR = challenges
WARMUP_DIR = $(CHALLENGES_DIR)/warm-up
EASY_DIR = $(CHALLENGES_DIR)/easy
MEDIUM_DIR = $(CHALLENGES_DIR)/medium
HARD_DIR = $(CHALLENGES_DIR)/hard
EXTREME_DIR = $(CHALLENGES_DIR)/extreme

# Find all challenge directories
WARMUP_CHALLENGES = $(shell find $(WARMUP_DIR) -maxdepth 1 -type d -name "[0-9]*" | sort)
EASY_CHALLENGES = $(shell find $(EASY_DIR) -maxdepth 1 -type d -name "[0-9]*" | sort)
MEDIUM_CHALLENGES = $(shell find $(MEDIUM_DIR) -maxdepth 1 -type d -name "[0-9]*" | sort)
HARD_CHALLENGES = $(shell find $(HARD_DIR) -maxdepth 1 -type d -name "[0-9]*" | sort)
EXTREME_CHALLENGES = $(shell find $(EXTREME_DIR) -maxdepth 1 -type d -name "[0-9]*" | sort)

ALL_CHALLENGES = $(WARMUP_CHALLENGES) $(EASY_CHALLENGES) $(MEDIUM_CHALLENGES) $(HARD_CHALLENGES) $(EXTREME_CHALLENGES)

.PHONY: all test clean test-warmup test-easy test-medium test-hard test-extreme help install-deps

# Default target
all: test

# Help target
help:
	@echo "Advanced C Challenges - Available targets:"
	@echo ""
	@echo "  test          - Run all tests"
	@echo "  test-warmup   - Run warm-up tests"
	@echo "  test-easy     - Run easy tests"
	@echo "  test-medium   - Run medium tests"
	@echo "  test-hard     - Run hard tests"
	@echo "  test-extreme  - Run extreme tests"
	@echo "  clean         - Clean all build artifacts"
	@echo "  install-deps  - Install dependencies (Ubuntu/Debian)"
	@echo "  help          - Show this help message"
	@echo ""
	@echo "Individual challenges:"
	@echo "  make -C challenges/easy/001-array-sum test"

# Test targets
test: test-warmup test-easy test-medium test-hard test-extreme
	@echo ""
	@echo "🎉 All tests completed!"

test-warmup:
	@echo "🔥 Running Warm-up Challenges..."
	@for challenge in $(WARMUP_CHALLENGES); do \
		echo "  Testing $$challenge..."; \
		$(MAKE) -C $$challenge test || exit 1; \
	done

test-easy:
	@echo "🔥 Running Easy Challenges..."
	@for challenge in $(EASY_CHALLENGES); do \
		echo "  Testing $$challenge..."; \
		$(MAKE) -C $$challenge test || exit 1; \
	done

test-medium:
	@echo "🔥 Running Medium Challenges..."
	@for challenge in $(MEDIUM_CHALLENGES); do \
		echo "  Testing $$challenge..."; \
		$(MAKE) -C $$challenge test || exit 1; \
	done

test-hard:
	@echo "🔥 Running Hard Challenges..."
	@for challenge in $(HARD_CHALLENGES); do \
		echo "  Testing $$challenge..."; \
		$(MAKE) -C $$challenge test || exit 1; \
	done

test-extreme:
	@echo "🔥 Running Extreme Challenges..."
	@for challenge in $(EXTREME_CHALLENGES); do \
		echo "  Testing $$challenge..."; \
		$(MAKE) -C $$challenge test || exit 1; \
	done

# Clean all build artifacts
clean:
	@echo "🧹 Cleaning build artifacts..."
	@for challenge in $(ALL_CHALLENGES); do \
		$(MAKE) -C $$challenge clean 2>/dev/null || true; \
	done
	@find . -name "*.o" -delete
	@find . -name "test_*" -type f -delete
	@echo "✅ Clean complete!"

# Install dependencies (Ubuntu/Debian)
install-deps:
	@echo "📦 Installing dependencies..."
	@sudo apt-get update
	@sudo apt-get install -y build-essential cmocka-dev cmake valgrind
	@echo "✅ Dependencies installed!"

# Show challenge statistics
stats:
	@echo "📊 Challenge Statistics:"
	@echo "  Warm-up:  $(words $(WARMUP_CHALLENGES)) challenges"
	@echo "  Easy:     $(words $(EASY_CHALLENGES)) challenges"
	@echo "  Medium:   $(words $(MEDIUM_CHALLENGES)) challenges"
	@echo "  Hard:     $(words $(HARD_CHALLENGES)) challenges"
	@echo "  Extreme:  $(words $(EXTREME_CHALLENGES)) challenges"
	@echo "  Total:    $(words $(ALL_CHALLENGES)) challenges"

# Development helpers
dev-setup: install-deps
	@echo "🛠️  Setting up development environment..."
	@chmod +x scripts/generate.sh
	@echo "✅ Development setup complete!"

# Run with valgrind (memory checking)
test-valgrind:
	@echo "🔍 Running tests with Valgrind..."
	@for challenge in $(ALL_CHALLENGES); do \
		echo "  Memory checking $$challenge..."; \
		$(MAKE) -C $$challenge test-valgrind || exit 1; \
	done

