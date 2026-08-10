/**
 * heap_sort.c — 堆排序实现
 *
 * 算法思想：利用最大堆数据结构 ——
 * 1. 将数组构建为最大堆
 * 2. 依次将堆顶（最大值）与末尾元素交换，然后调整堆
 *
 * 时间复杂度：O(n log n)  空间复杂度：O(1)
 * 稳定性：不稳定
 */

#include <stdio.h>

/* 交换两个元素 */
static void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

/* 对以 root 为根的子树进行堆化（下沉操作） */
static void heapify(int arr[], int n, int root)
{
    int largest = root;       /* 假设根最大 */
    int left  = 2 * root + 1; /* 左子节点 */
    int right = 2 * root + 2; /* 右子节点 */

    /* 找出三者中的最大值 */
    if (left < n && arr[left] > arr[largest])
        largest = left;
    if (right < n && arr[right] > arr[largest])
        largest = right;

    /* 如果根不是最大，交换并递归堆化 */
    if (largest != root) {
        swap(&arr[root], &arr[largest]);
        heapify(arr, n, largest);
    }
}

/* 对外接口 */
void heap_sort(int arr[], int n)
{
    /* 1. 构建最大堆：从最后一个非叶子节点开始 */
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    /* 2. 逐个提取堆顶元素 */
    for (int i = n - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]);   /* 将当前最大值移到末尾 */
        heapify(arr, i, 0);       /* 对剩余元素重新堆化 */
    }
}

/* ---------- 测试 ---------- */
#ifdef TEST
int main(void)
{
    int arr[] = {12, 11, 13, 5, 6, 7};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("堆排序前: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    heap_sort(arr, n);

    printf("堆排序后: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    return 0;
}
#endif
