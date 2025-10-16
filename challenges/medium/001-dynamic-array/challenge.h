#ifndef CHALLENGE_H
#define CHALLENGE_H

#include <stddef.h>

/**
 * @brief Dynamic array structure
 */
struct DynamicArray {
    int* data;         ///< Pointer to the array data
    size_t size;       ///< Current number of elements
    size_t capacity;   ///< Maximum number of elements before reallocation
};

/**
 * @brief Create a new dynamic array
 * 
 * @param initial_capacity Initial capacity of the array
 * @return Pointer to the new dynamic array, or NULL if allocation fails
 */
struct DynamicArray* create_dynamic_array(size_t initial_capacity);

/**
 * @brief Add an element to the end of the array
 * 
 * @param arr Pointer to the dynamic array
 * @param value Value to add
 * @return 0 on success, -1 on failure
 */
int push_back(struct DynamicArray* arr, int value);

/**
 * @brief Remove the last element from the array
 * 
 * @param arr Pointer to the dynamic array
 * @return The removed value, or 0 if array is empty
 */
int pop_back(struct DynamicArray* arr);

/**
 * @brief Get element at specific index
 * 
 * @param arr Pointer to the dynamic array
 * @param index Index of the element
 * @return The element value, or 0 if index is invalid
 */
int get_at(struct DynamicArray* arr, size_t index);

/**
 * @brief Set element at specific index
 * 
 * @param arr Pointer to the dynamic array
 * @param index Index of the element
 * @param value New value to set
 * @return 0 on success, -1 on failure
 */
int set_at(struct DynamicArray* arr, size_t index, int value);

/**
 * @brief Get current size of the array
 * 
 * @param arr Pointer to the dynamic array
 * @return Current size, or 0 if arr is NULL
 */
size_t get_size(struct DynamicArray* arr);

/**
 * @brief Free all memory associated with the dynamic array
 * 
 * @param arr Pointer to the dynamic array to destroy
 */
void destroy_dynamic_array(struct DynamicArray* arr);

#endif // CHALLENGE_H

