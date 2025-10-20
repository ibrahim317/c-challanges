#!/bin/bash

# C Challenges - Playground Generator
# This script helps users create a local playground to work on challenges

set -e

PLAYGROUND_DIR="playground"
CHALLENGES_DIR="challenges"

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Function to print colored output
print_color() {
    printf "${1}${2}${NC}\n"
}

# Function to show usage
show_usage() {
    echo "Usage: $0 [OPTIONS]"
    echo ""
    echo "Options:"
    echo "  -h, --help              Show this help message"
    echo "  -a, --all               Generate all challenges"
    echo "  -d, --difficulty LEVEL  Generate challenges for specific difficulty (warm-up, easy, medium, hard, extreme)"
    echo "  -c, --challenge NAME    Generate specific challenge"
    echo "  -k, --keep              Keep existing changes in playground"
    echo ""
    echo "Examples:"
    echo "  $0 -a                   # Generate all challenges"
    echo "  $0 -d easy              # Generate all easy challenges"
    echo "  $0 -c 001-array-sum     # Generate specific challenge"
    echo "  $0 -d medium -k         # Generate medium challenges, keep existing changes"
}

# Function to check if CMocka is installed
check_dependencies() {
    print_color $BLUE "🔍 Checking dependencies..."
    
    if ! command -v gcc &> /dev/null; then
        print_color $RED "❌ GCC compiler not found. Please install build-essential."
        exit 1
    fi
    
    if ! pkg-config --exists cmocka; then
        print_color $YELLOW "⚠️  CMocka not found. Installing..."
        if command -v apt-get &> /dev/null; then
            sudo apt-get update && sudo apt-get install -y cmocka-dev
        elif command -v brew &> /dev/null; then
            brew install cmocka
        else
            print_color $RED "❌ Please install CMocka manually. See README.md for instructions."
            exit 1
        fi
    fi
    
    print_color $GREEN "✅ Dependencies OK"
}

# Function to create playground structure
create_playground_structure() {
    local keep_changes=$1
    
    if [ "$keep_changes" = true ]; then
        print_color $BLUE "🔄 Updating existing playground (keeping changes)..."
    else
        print_color $BLUE "🏗️  Creating fresh playground..."
        rm -rf "$PLAYGROUND_DIR"
    fi
    
    mkdir -p "$PLAYGROUND_DIR"
}

# Function to copy challenge files
copy_challenge() {
    local challenge_path=$1
    local challenge_name=$(basename "$challenge_path")
    local playground_challenge="$PLAYGROUND_DIR/$challenge_name"
    
    print_color $BLUE "  📋 Copying $challenge_name..."
    
    mkdir -p "$playground_challenge"
    
    # Copy essential files
    cp "$challenge_path/README.md" "$playground_challenge/" 2>/dev/null || true
    cp "$challenge_path/challenge.h" "$playground_challenge/" 2>/dev/null || true
    cp "$challenge_path/test_challenge.c" "$playground_challenge/" 2>/dev/null || true
    cp "$challenge_path/Makefile" "$playground_challenge/" 2>/dev/null || true
    
    # Create solution template if it doesn't exist
    if [ ! -f "$playground_challenge/solution.c" ]; then
        cat > "$playground_challenge/solution.c" << 'EOF'
#include "challenge.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// TODO: Implement the functions declared in challenge.h
// Remove this comment and add your implementation here

EOF
    fi
    
    # Create a simple Makefile that includes solution.c
    if [ ! -f "$playground_challenge/Makefile.local" ]; then
        cat > "$playground_challenge/Makefile.local" << 'EOF'
# Local Makefile that includes solution.c
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g -O2
LDFLAGS = -L/usr/local/lib -lcmocka -lpthread -lm -Wl,-rpath=/usr/local/lib

# Include solution.c in the build
SOLUTION = solution.c

test-local: $(SOLUTION)
	$(CC) $(CFLAGS) -o test_local test_challenge.c $(SOLUTION) $(LDFLAGS)
	./test_local

clean-local:
	rm -f test_local *.o

.PHONY: test-local clean-local
EOF
    fi
}

# Function to generate challenges by difficulty
generate_by_difficulty() {
    local difficulty=$1
    local keep_changes=$2
    
    local difficulty_dir="$CHALLENGES_DIR/$difficulty"
    
    if [ ! -d "$difficulty_dir" ]; then
        print_color $RED "❌ Difficulty level '$difficulty' not found"
        exit 1
    fi
    
    print_color $GREEN "🎯 Generating $difficulty challenges..."
    
    local challenges=($(find "$difficulty_dir" -maxdepth 1 -type d -name "[0-9]*" | sort))
    
    if [ ${#challenges[@]} -eq 0 ]; then
        print_color $YELLOW "⚠️  No challenges found for difficulty '$difficulty'"
        return
    fi
    
    for challenge in "${challenges[@]}"; do
        copy_challenge "$challenge"
    done
    
    print_color $GREEN "✅ Generated ${#challenges[@]} $difficulty challenges"
}

# Function to generate specific challenge
generate_challenge() {
    local challenge_name=$1
    local keep_changes=$2
    
    print_color $GREEN "🎯 Generating challenge: $challenge_name"
    
    # Find the challenge in any difficulty folder
    local challenge_path=$(find "$CHALLENGES_DIR" -name "$challenge_name" -type d | head -n 1)
    
    if [ -z "$challenge_path" ]; then
        print_color $RED "❌ Challenge '$challenge_name' not found"
        print_color $YELLOW "Available challenges:"
        find "$CHALLENGES_DIR" -type d -name "[0-9]*" | sort
        exit 1
    fi
    
    copy_challenge "$challenge_path"
    print_color $GREEN "✅ Generated challenge: $challenge_name"
}

# Function to generate all challenges
generate_all() {
    local keep_changes=$1
    
    print_color $GREEN "🎯 Generating all challenges..."
    
    local difficulties=("warm-up" "easy" "medium" "hard" "extreme")
    
    for difficulty in "${difficulties[@]}"; do
        generate_by_difficulty "$difficulty" "$keep_changes"
    done
    
    print_color $GREEN "✅ Generated all challenges!"
}

# Function to create playground README
create_playground_readme() {
    cat > "$PLAYGROUND_DIR/README.md" << 'EOF'
# C Challenges - Playground

This directory contains your local workspace for solving C programming challenges.

## Quick Start

1. Navigate to any challenge directory:
   ```bash
   cd 001-array-sum
   ```

2. Read the challenge description:
   ```bash
   cat README.md
   ```

3. Implement your solution in `solution.c`:
   ```bash
   vim solution.c
   ```

4. Test your solution:
   ```bash
   make -f Makefile.local test-local
   ```

5. When ready, test with the official test suite:
   ```bash
   make test
   ```

## Directory Structure

Each challenge directory contains:
- `README.md` - Challenge description and requirements
- `challenge.h` - Function signatures to implement
- `test_challenge.c` - CMocka test suite
- `Makefile` - Official build system
- `Makefile.local` - Local build system (includes solution.c)
- `solution.c` - Your implementation (create this)

## Tips

- Start with the challenge description in `README.md`
- Use `Makefile.local` for quick testing during development
- Use the official `Makefile` for final validation
- Check the test file to understand expected behavior
- Use `gdb` or `valgrind` for debugging

Happy coding! 🎉
EOF
}

# Function to show final instructions
show_final_instructions() {
    print_color $GREEN "🎉 Playground generation complete!"
    print_color $BLUE ""
    print_color $BLUE "Next steps:"
    print_color $BLUE "1. cd $PLAYGROUND_DIR"
    print_color $BLUE "2. Pick a challenge (e.g., cd 001-array-sum)"
    print_color $BLUE "3. Read README.md to understand the challenge"
    print_color $BLUE "4. Implement your solution in solution.c"
    print_color $BLUE "5. Test with: make -f Makefile.local test-local"
    print_color $BLUE ""
    print_color $YELLOW "💡 Pro tip: Use 'make -C challenges/easy/001-array-sum test' to run official tests"
}

# Main function
main() {
    local generate_all_flag=false
    local difficulty=""
    local challenge_name=""
    local keep_changes=false
    
    # Parse command line arguments
    while [[ $# -gt 0 ]]; do
        case $1 in
            -h|--help)
                show_usage
                exit 0
                ;;
            -a|--all)
                generate_all_flag=true
                shift
                ;;
            -d|--difficulty)
                difficulty="$2"
                shift 2
                ;;
            -c|--challenge)
                challenge_name="$2"
                shift 2
                ;;
            -k|--keep)
                keep_changes=true
                shift
                ;;
            *)
                print_color $RED "❌ Unknown option: $1"
                show_usage
                exit 1
                ;;
        esac
    done
    
    # Check if we're in the right directory
    if [ ! -d "$CHALLENGES_DIR" ]; then
        print_color $RED "❌ Please run this script from the advanced-c-challenges root directory"
        exit 1
    fi
    
    # Check dependencies
    check_dependencies
    
    # Create playground structure
    create_playground_structure "$keep_changes"
    
    # Generate based on arguments
    if [ "$generate_all_flag" = true ]; then
        generate_all "$keep_changes"
    elif [ -n "$difficulty" ]; then
        generate_by_difficulty "$difficulty" "$keep_changes"
    elif [ -n "$challenge_name" ]; then
        generate_challenge "$challenge_name" "$keep_changes"
    else
        print_color $YELLOW "⚠️  No generation option specified. Use --help for usage."
        exit 1
    fi
    
    # Create playground README
    create_playground_readme
    
    # Show final instructions
    show_final_instructions
}

# Run main function with all arguments
main "$@"

