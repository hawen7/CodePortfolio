#ifndef SORT_H
#define SORT_H

#include <stddef.h>

void insertion_sort(int *a, size_t n);
void quick_sort(int *a, size_t n);
void heap_sort(int *a, size_t n);
int  binary_search(const int *a, size_t n, int key);   /* 返回下标，未命中 -1 */
int  is_sorted(const int *a, size_t n);

#endif /* SORT_H */
