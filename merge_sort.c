/**
 * merge_sort.c — 归并排序实现
 *
 * 算法思想：分治法 —— 将数组递归拆分为两半，
 * 分别排序后再合并成有序数组。
 */

#include "sort.h"
#include <stdlib.h>   /* malloc, free, NULL */

/* 合并两个有序子数组 arr[left..mid] 和 arr[mid+1..right] */
static int merge(int arr[], size_t left, size_t mid, size_t right)
{
    size_t n1 = mid - left + 1;
    size_t n2 = right - mid;

    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));

    if (L == NULL || R == NULL) {
        free(L);  /* free(NULL) 安全 */
        free(R);
        return -1;  /* 分配失败 */
    }

    for (size_t i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (size_t j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    size_t i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L);
    free(R);
    return 0;
}

static int merge_sort_range(int arr[], size_t left, size_t right)
{
    if (left < right) {
        size_t mid = left + (right - left) / 2;

        if (merge_sort_range(arr, left, mid) != 0) return -1;
        if (merge_sort_range(arr, mid + 1, right) != 0) return -1;

        return merge(arr, left, mid, right);
    }
    return 0;
}

void merge_sort(int arr[], size_t n)
{
    if (arr == NULL || n <= 1)
        return;
    merge_sort_range(arr, 0, n - 1);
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
    int arr[] = {38, 27, 43, 3, 9, 82, 10};
    size_t n = sizeof(arr) / sizeof(arr[0]);

    printf("归并排序前: ");
    print_array(arr, n);

    merge_sort(arr, n);

    printf("归并排序后: ");
    print_array(arr, n);

    return 0;
}
#endif
