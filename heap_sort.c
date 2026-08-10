/**
 * heap_sort.c — 堆排序实现
 *
 * 算法思想：利用最大堆 ——
 * 1. 构建最大堆
 * 2. 依次将堆顶（最大值）与末尾元素交换，然后调整堆
 */

#include "sort.h"

/* 对以 root 为根的子树进行堆化（下沉操作），迭代实现避免栈溢出 */
static void heapify(int arr[], size_t n, size_t root)
{
    while (1) {
        size_t largest = root;
        size_t left  = 2 * root + 1;
        size_t right = 2 * root + 2;

        if (left < n && arr[left] > arr[largest])
            largest = left;
        if (right < n && arr[right] > arr[largest])
            largest = right;

        if (largest == root)
            break;

        swap(&arr[root], &arr[largest]);
        root = largest;  /* 继续向下调整 */
    }
}

void heap_sort(int arr[], size_t n)
{
    if (arr == NULL || n <= 1)
        return;

    /* 构建最大堆 */
    for (size_t i = n / 2; i > 0; i--)
        heapify(arr, n, i - 1);

    /* 逐个提取堆顶 */
    for (size_t i = n - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]);
        heapify(arr, i, 0);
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
    int arr[] = {12, 11, 13, 5, 6, 7};
    size_t n = sizeof(arr) / sizeof(arr[0]);

    printf("堆排序前: ");
    print_array(arr, n);

    heap_sort(arr, n);

    printf("堆排序后: ");
    print_array(arr, n);

    return 0;
}
#endif
