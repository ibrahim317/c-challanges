#ifndef CHALLENGE_H
#define CHALLENGE_H

#include <stddef.h>

/**
 * @brief Linked list node structure
 */
struct Node {
    int data;           ///< Integer data stored in the node
    struct Node* next;  ///< Pointer to the next node in the list
};

/**
 * @brief Create a new linked list node
 * 
 * This function allocates memory for a new linked list node and initializes
 * it with the provided data. The next pointer is set to NULL.
 * 
 * @param data Integer value to store in the node
 * @return Pointer to the newly created node, or NULL if memory allocation fails
 */
struct Node* create_node(int data);

#endif // CHALLENGE_H

