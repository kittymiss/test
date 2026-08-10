#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// ===== 原代码：快速排序 =====
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}
// ===== 原代码结束 =====


// 判断数组是否升序排列
int isSorted(int arr[], int size) {
    for (int i = 1; i < size; i++) {
        if (arr[i - 1] > arr[i]) {
            return 0;  // 未排序
        }
    }
    return 1;  // 已排序
}

// 复制数组
void copyArray(int src[], int dest[], int size) {
    for (int i = 0; i < size; i++) {
        dest[i] = src[i];
    }
}

// 打印数组（最多打印20个元素）
void printArray(int arr[], int size) {
    printf("[ ");
    int limit = size < 20 ? size : 20;
    for (int i = 0; i < limit; i++) {
        printf("%d ", arr[i]);
    }
    if (size > 20) printf("... ");
    printf("]");
}

// 运行一次测试
int runTest(const char *name, int input[], int size) {
    // 复制一份用于排序
    int *arr = (int *)malloc(size * sizeof(int));
    if (arr == NULL && size > 0) {
        printf("  ❌ 内存分配失败\n");
        return 0;
    }
    copyArray(input, arr, size);

    quickSort(arr, 0, size - 1);

    int passed = isSorted(arr, size);
    printf("  %s → ", passed ? "✅" : "❌");

    int limit = size < 15 ? size : 10;
    printf("[ ");
    for (int i = 0; i < limit; i++) {
        printf("%d ", arr[i]);
    }
    if (size > 15) printf("... ");
    printf("]");
    printf("  (%d 个元素)", size);
    printf("\n");

    free(arr);
    return passed;
}

int main() {
    int passed = 0, total = 0;

    printf("========================================\n");
    printf("     快速排序 — 单元测试\n");
    printf("========================================\n\n");

    // --- 测试 1：普通数组 ---
    total++;
    printf("测试 %d：普通随机数组\n", total);
    int t1[] = {64, 34, 25, 12, 22, 11, 90, 45, 77, 3};
    if (runTest("排序结果", t1, 10)) passed++;

    // --- 测试 2：已排序数组 ---
    total++;
    printf("\n测试 %d：已排序数组（边界情况）\n", total);
    int t2[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    if (runTest("排序结果", t2, 10)) passed++;

    // --- 测试 3：逆序数组 ---
    total++;
    printf("\n测试 %d：逆序数组（边界情况）\n", total);
    int t3[] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    if (runTest("排序结果", t3, 10)) passed++;

    // --- 测试 4：包含重复元素 ---
    total++;
    printf("\n测试 %d：包含重复元素的数组\n", total);
    int t4[] = {4, 2, 4, 2, 7, 4, 9, 2, 1, 7};
    if (runTest("排序结果", t4, 10)) passed++;

    // --- 测试 5：所有元素相同 ---
    total++;
    printf("\n测试 %d：所有元素相同（边界情况）\n", total);
    int t5[] = {5, 5, 5, 5, 5, 5, 5, 5};
    if (runTest("排序结果", t5, 8)) passed++;

    // --- 测试 6：单元素 ---
    total++;
    printf("\n测试 %d：单元素数组（边界情况）\n", total);
    int t6[] = {42};
    if (runTest("排序结果", t6, 1)) passed++;

    // --- 测试 7：两个元素 ---
    total++;
    printf("\n测试 %d：两个元素\n", total);
    int t7[] = {99, 1};
    if (runTest("排序结果", t7, 2)) passed++;

    // --- 测试 8：包含负数 ---
    total++;
    printf("\n测试 %d：包含负数的数组\n", total);
    int t8[] = {-5, 3, -8, 0, 12, -3, 7, -1};
    if (runTest("排序结果", t8, 8)) passed++;

    // --- 测试 9：包含大数 ---
    total++;
    printf("\n测试 %d：包含大值和小值\n", total);
    int t9[] = {99999, -99999, 0, 2147483647, -2147483647, 100, -100};
    if (runTest("排序结果", t9, 7)) passed++;

    // --- 测试 10：大规模随机数组 ---
    total++;
    printf("\n测试 %d：大规模随机数组（10000 个元素）\n", total);
    srand((unsigned int)time(NULL));
    int largeSize = 10000;
    int *t10 = (int *)malloc(largeSize * sizeof(int));
    if (t10 != NULL) {
        for (int i = 0; i < largeSize; i++) {
            t10[i] = rand() % 100000 - 50000;  // [-50000, 50000)
        }
        if (runTest("大规模排序", t10, largeSize)) passed++;
        free(t10);
    } else {
        printf("  ❌ 内存分配失败\n");
    }

    // --- 测试 11：偶数长度 / 奇数长度 ---
    total++;
    printf("\n测试 %d：奇数长度数组\n", total);
    int t11[] = {7, 2, 9, 1, 6};
    if (runTest("排序结果", t11, 5)) passed++;

    total++;
    printf("\n测试 %d：偶数长度数组\n", total);
    int t12[] = {8, 3, 5, 2};
    if (runTest("排序结果", t12, 4)) passed++;

    // --- 总结 ---
    printf("\n========================================\n");
    printf("      结果：%d / %d 通过\n", passed, total);
    printf("========================================\n");

    if (passed == total) {
        printf("\n🎉 全部测试通过！\n");
    } else {
        printf("\n⚠️  有 %d 个测试未通过，请检查。\n", total - passed);
    }

    return (passed == total) ? 0 : 1;
}
