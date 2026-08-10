/**
 * bubble_sort.c — 冒泡排序实现
 *
 * 算法思想：重复遍历数组，比较相邻元素并交换，
 * 每轮将当前最大（最小）值"冒泡"到正确位置。
 *
 * 时间复杂度：O(n²)  空间复杂度：O(1)
 * 稳定性：稳定
 */

#include <stdio.h>
#include <stdbool.h>

/* 交换两个元素 */
static void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

/* 对外接口：带优化的冒泡排序 */
void bubble_sort(int arr[], int n)
{
    bool swapped;

    for (int i = 0; i < n - 1; i++) {
        swapped = false;

        /* 每轮将最大值冒泡到末尾 */
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
                swapped = true;
            }
        }

        /* 如果本轮没有发生交换，说明已经有序 */
        if (!swapped)
            break;
    }
}

/* ---------- 测试 ---------- */
#ifdef TEST
int main(void)
{
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("冒泡排序前: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    bubble_sort(arr, n);

    printf("冒泡排序后: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    return 0;
}
#endif
