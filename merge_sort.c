/**
 * merge_sort.c — 归并排序实现
 *
 * 算法思想：分治法 —— 将数组递归拆分为两半，
 * 分别排序后再合并成有序数组。
 *
 * 时间复杂度：O(n log n)  空间复杂度：O(n)
 * 稳定性：稳定
 */

#include <stdio.h>
#include <stdlib.h>

/* 合并两个有序子数组 arr[left..mid] 和 arr[mid+1..right] */
static void merge(int arr[], int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    /* 创建临时数组 */
    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    /* 归并 */
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    /* 复制剩余元素 */
    while (i < n1)
        arr[k++] = L[i++];
    while (j < n2)
        arr[k++] = R[j++];

    free(L);
    free(R);
}

/* 递归归并排序 */
static void merge_sort_recursive(int arr[], int left, int right)
{
    if (left < right) {
        int mid = left + (right - left) / 2;

        merge_sort_recursive(arr, left, mid);
        merge_sort_recursive(arr, mid + 1, right);

        merge(arr, left, mid, right);
    }
}

/* 对外接口 */
void merge_sort(int arr[], int n)
{
    if (n <= 1)
        return;
    merge_sort_recursive(arr, 0, n - 1);
}

/* ---------- 测试 ---------- */
#ifdef TEST
int main(void)
{
    int arr[] = {38, 27, 43, 3, 9, 82, 10};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("归并排序前: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    merge_sort(arr, n);

    printf("归并排序后: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    return 0;
}
#endif
