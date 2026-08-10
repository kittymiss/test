/**
 * bubble_sort.c — 冒泡排序实现（带提前终止优化）
 *
 * 算法思想：重复遍历数组比较相邻元素并交换，
 * 每轮将当前最大值"冒泡"到正确位置。
 */

#include "sort.h"
#include <stdbool.h>

void bubble_sort(int arr[], size_t n)
{
    if (arr == NULL || n <= 1)
        return;

    for (size_t i = 0; i < n - 1; i++) {
        bool swapped = false;

        for (size_t j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
                swapped = true;
            }
        }

        if (!swapped)
            break;
    }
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
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    size_t n = sizeof(arr) / sizeof(arr[0]);

    printf("冒泡排序前: ");
    print_array(arr, n);

    bubble_sort(arr, n);

    printf("冒泡排序后: ");
    print_array(arr, n);

    return 0;
}
#endif
