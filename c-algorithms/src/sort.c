#include "sort.h"

static void swap(int *x, int *y) { int t = *x; *x = *y; *y = t; }

void insertion_sort(int *a, size_t n)
{
    for (size_t i = 1; i < n; ++i) {
        int key = a[i];
        size_t j = i;
        while (j > 0 && a[j - 1] > key) { a[j] = a[j - 1]; --j; }
        a[j] = key;
    }
}

/* 三点取中 + 小区间插入排序，避免有序数组退化 */
static size_t median3(int *a, size_t lo, size_t hi)
{
    size_t mid = lo + (hi - lo) / 2;
    if (a[lo] > a[mid])  swap(&a[lo], &a[mid]);
    if (a[lo] > a[hi])   swap(&a[lo], &a[hi]);
    if (a[mid] > a[hi])  swap(&a[mid], &a[hi]);
    swap(&a[mid], &a[hi - 1]);
    return hi - 1;
}

static void qsort_range(int *a, size_t lo, size_t hi)
{
    if (hi - lo <= 12) { insertion_sort(a + lo, hi - lo + 1); return; }
    size_t p = median3(a, lo, hi);
    int pivot = a[p];
    size_t i = lo, j = p;
    while (i < j) {
        while (i < j && a[i] <= pivot) ++i;
        if (i < j) a[j--] = a[i];
        while (i < j && a[j] >= pivot) --j;
        if (i < j) a[i++] = a[j];
    }
    a[i] = pivot;
    if (i > lo) qsort_range(a, lo, i - 1);
    qsort_range(a, i + 1, hi);
}

void quick_sort(int *a, size_t n)
{
    if (n > 1) qsort_range(a, 0, n - 1);
}

static void sift_down(int *a, size_t start, size_t end)
{
    size_t root = start;
    while (root * 2 + 1 <= end) {
        size_t child = root * 2 + 1;
        if (child + 1 <= end && a[child + 1] > a[child]) ++child;
        if (a[root] >= a[child]) return;
        swap(&a[root], &a[child]);
        root = child;
    }
}

void heap_sort(int *a, size_t n)
{
    if (n < 2) return;
    for (size_t i = n / 2; i-- > 0;) sift_down(a, i, n - 1);
    for (size_t i = n - 1; i > 0; --i) {
        swap(&a[0], &a[i]);
        sift_down(a, 0, i - 1);
    }
}

int binary_search(const int *a, size_t n, int key)
{
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (a[mid] == key) return (int)mid;
        if (a[mid] < key) lo = mid + 1; else hi = mid;
    }
    return -1;
}

int is_sorted(const int *a, size_t n)
{
    for (size_t i = 1; i < n; ++i) if (a[i - 1] > a[i]) return 0;
    return 1;
}
