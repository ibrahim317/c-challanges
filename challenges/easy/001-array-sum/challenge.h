#ifndef CHALLENGE_H
#define CHALLENGE_H

#include <stddef.h>

/**
 * @brief Calculate the sum of all elements in an integer array
 * 
 * This function calculates the sum of all elements in the given integer array
 * using pointer arithmetic. It handles edge cases like null pointers and empty arrays.
 * 
 * @param arr Pointer to the integer array
 * @param size Number of elements in the array
 * @return Sum of all array elements, or 0 if arr is NULL or size is 0
 */
int array_sum(int* arr, size_t size);

#endif // CHALLENGE_H

