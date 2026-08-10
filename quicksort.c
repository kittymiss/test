/**
 * quicksort.c — 快速排序实现（三数取中优化）
 *
 * 算法思想：分治法 —— 选取 pivot 将数组划分为两部分，
 * 递归排序左右子数组。
 */

#include "sort.h"

/* 三数取中：返回 arr[low], arr[mid], arr[high] 的中值索引 */
static size_t median_of_three(int arr[], size_t low, size_t high)
{
    size_t mid = low + (high - low) / 2;

    int a = arr[low], b = arr[mid], c = arr[high];
    if ((a <= b && b <= c) || (c <= b && b <= a)) return mid;
    if ((b <= a && a <= c) || (c <= a && a <= b)) return low;
    return high;
}

/* 分区：返回 pivot 最终所在位置 */
static size_t partition(int arr[], size_t low, size_t high)
{
    /* 三数取中选 pivot 并交换到末尾 */
    size_t pivot_idx = median_of_three(arr, low, high);
    swap(&arr[pivot_idx], &arr[high]);

    int pivot = arr[high];
    size_t i = low;  /* i 指向下一个 < pivot 元素应放的位置 */

    for (size_t j = low; j < high; j++) {
        if (arr[j] < pivot) {
            if (i != j) swap(&arr[i], &arr[j]);
            i++;
        }
    }
    swap(&arr[i], &arr[high]);
    return i;
}

/* 递归快速排序 */
static void quick_sort_range(int arr[], size_t low, size_t high)
{
    while (low < high) {
        size_t pi = partition(arr, low, high);

        /* 尾递归优化：先处理较短的一侧，另一侧用循环 */
        if (pi - low < high - pi) {
            quick_sort_range(arr, low, pi > 0 ? pi - 1 : 0);
            low = pi + 1;
        } else {
            quick_sort_range(arr, pi + 1, high);
            high = pi > 0 ? pi - 1 : 0;
        }
    }
}

void quick_sort(int arr[], size_t n)
{
    if (arr == NULL || n <= 1)
        return;
    quick_sort_range(arr, 0, n - 1);
}

/* ---------- 测试 ---------- */
#ifdef TEST
#include <stdio.h>

static void print_array(const int arr[], size_t n)
{
    for (size_t i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main(void)
{
    int arr[] = {64, 34, 25, 12, 22, 11, 90, 45, 77, 3};
    size_t n = sizeof(arr) / sizeof(arr[0]);

    printf("排序前：");
    print_array(arr, n);

    quick_sort(arr, n);

    printf("排序后：");
    print_array(arr, n);

    return 0;
}
#endif
