#ifndef CHALLENGE_H
#define CHALLENGE_H

/**
 * @brief 2D point structure
 */
struct Point {
    int x;  ///< X coordinate
    int y;  ///< Y coordinate
};

/**
 * @brief Create a new Point struct
 * 
 * This function allocates memory for a new Point struct and initializes
 * it with the provided x and y coordinates.
 * 
 * @param x X coordinate of the point
 * @param y Y coordinate of the point
 * @return Pointer to the newly created Point struct, or NULL if memory allocation fails
 */
struct Point* create_point(int x, int y);

#endif // CHALLENGE_H

