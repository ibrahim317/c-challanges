#ifndef CHALLENGE_H
#define CHALLENGE_H

#include <stddef.h>

typedef int (*compare_fn)(int a, int b);
typedef void (*foreach_fn)(int value, int index);

void sort_array(int* arr, size_t size, compare_fn comparator);
void foreach(int* arr, size_t size, foreach_fn callback);
int* filter(int* arr, size_t size, int (*predicate)(int), size_t* out_size);
int* map(int* arr, size_t size, int (*transform)(int));

#endif // CHALLENGE_H

