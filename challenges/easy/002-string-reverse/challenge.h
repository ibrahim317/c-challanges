#ifndef CHALLENGE_H
#define CHALLENGE_H

/**
 * @brief Reverse a null-terminated string in-place
 * 
 * This function reverses the characters in a null-terminated string by modifying
 * the original string. It uses pointer arithmetic and character swapping to achieve
 * the reversal without additional memory allocation.
 * 
 * @param str Pointer to the null-terminated string to reverse
 *            If str is NULL, the function does nothing
 */
void string_reverse(char* str);

#endif // CHALLENGE_H

