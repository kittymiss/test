#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// 交换两个整数的值
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// 分区函数：选取最右侧元素作为基准值 (pivot)，
// 将小于基准值的元素放在左侧，大于等于基准值的放在右侧
// 返回基准值最终所在的位置
int partition(int arr[], int low, int high) {
    int pivot = arr[high];   // 选取最右侧元素作为基准值
    int i = low - 1;         // i 指向小于基准值区域的最后一个元素

    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    // 将基准值放到正确的位置
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

// 快速排序递归实现
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        // 分区，获取基准值索引
        int pi = partition(arr, low, high);

        // 递归排序左右两部分
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// 打印数组
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[] = {64, 34, 25, 12, 22, 11, 90, 45, 77, 3};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("排序前：");
    printArray(arr, n);

    quickSort(arr, 0, n - 1);

    printf("排序后：");
    printArray(arr, n);

    return 0;
}
