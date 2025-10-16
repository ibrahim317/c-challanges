# 002 - Binary Tree

## Description

This challenge introduces tree data structures and recursive algorithms. You'll implement a binary search tree with basic operations for insertion, search, and traversal.

## Requirements

Implement the following functions for a binary search tree:

### Data Structure

```c
struct TreeNode {
    int data;
    struct TreeNode* left;
    struct TreeNode* right;
};

struct BinaryTree {
    struct TreeNode* root;
    size_t size;
};
```

### Functions to Implement

```c
// Create a new binary tree
struct BinaryTree* create_binary_tree(void);

// Insert a value into the tree
int insert(struct BinaryTree* tree, int value);

// Search for a value in the tree
struct TreeNode* search(struct BinaryTree* tree, int value);

// Get the size of the tree
size_t get_tree_size(struct BinaryTree* tree);

// Check if tree is empty
int is_empty(struct BinaryTree* tree);

// Free all memory associated with the tree
void destroy_binary_tree(struct BinaryTree* tree);
```

## Examples

```c
struct BinaryTree* tree = create_binary_tree();
insert(tree, 50);
insert(tree, 30);
insert(tree, 70);
insert(tree, 20);
insert(tree, 40);

struct TreeNode* found = search(tree, 30);
// found points to node with data 30

size_t size = get_tree_size(tree);  // Returns 5
destroy_binary_tree(tree);
```

## Constraints

- Maintain binary search tree property (left < parent < right)
- Handle duplicate values (ignore them)
- All functions should handle null pointer parameters
- Use recursive algorithms where appropriate
- Properly manage memory allocation and deallocation

## Testing

Run the tests with:
```bash
make test
```

## Hints

- Use recursive helper functions for tree operations
- Remember to update the size counter on insertions
- Handle the case where the tree is empty
- Use `malloc()` for node allocation and `free()` for deallocation
- Consider using a recursive helper for tree destruction

## Learning Objectives

- Understanding tree data structures
- Implementing recursive algorithms
- Working with binary search trees
- Memory management for complex structures
- Understanding tree traversal concepts

This challenge teaches fundamental tree concepts that are essential for more advanced data structures.

