#ifndef CHALLENGE_H
#define CHALLENGE_H

#include <stddef.h>

/**
 * @brief Binary tree node structure
 */
struct TreeNode {
    int data;                    ///< Data stored in the node
    struct TreeNode* left;       ///< Pointer to left child
    struct TreeNode* right;      ///< Pointer to right child
};

/**
 * @brief Binary tree structure
 */
struct BinaryTree {
    struct TreeNode* root;       ///< Pointer to root node
    size_t size;                 ///< Number of nodes in the tree
};

/**
 * @brief Create a new binary tree
 * 
 * @return Pointer to the new binary tree, or NULL if allocation fails
 */
struct BinaryTree* create_binary_tree(void);

/**
 * @brief Insert a value into the binary search tree
 * 
 * @param tree Pointer to the binary tree
 * @param value Value to insert
 * @return 0 on success, -1 on failure
 */
int insert(struct BinaryTree* tree, int value);

/**
 * @brief Search for a value in the tree
 * 
 * @param tree Pointer to the binary tree
 * @param value Value to search for
 * @return Pointer to the node containing the value, or NULL if not found
 */
struct TreeNode* search(struct BinaryTree* tree, int value);

/**
 * @brief Get the size of the tree
 * 
 * @param tree Pointer to the binary tree
 * @return Number of nodes in the tree, or 0 if tree is NULL
 */
size_t get_tree_size(struct BinaryTree* tree);

/**
 * @brief Check if the tree is empty
 * 
 * @param tree Pointer to the binary tree
 * @return 1 if empty, 0 if not empty, -1 if tree is NULL
 */
int is_empty(struct BinaryTree* tree);

/**
 * @brief Free all memory associated with the binary tree
 * 
 * @param tree Pointer to the binary tree to destroy
 */
void destroy_binary_tree(struct BinaryTree* tree);

#endif // CHALLENGE_H

