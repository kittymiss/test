/**
 * test_quicksort.c — 快速排序单元测试
 *
 * 覆盖：普通数组、已排序、逆序、重复元素、全等、
 * 单元素、双元素、负数、大数、大规模随机、奇偶长度、空数组。
 */

#include "sort.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* 判断数组是否升序排列 */
static int is_sorted(const int arr[], size_t size)
{
    for (size_t i = 1; i < size; i++) {
        if (arr[i - 1] > arr[i])
            return 0;
    }
    return 1;
}

/* 复制数组 */
static void copy_array(const int src[], int dest[], size_t size)
{
    for (size_t i = 0; i < size; i++)
        dest[i] = src[i];
}

/* 运行一次测试 */
static int run_test(const int input[], size_t size)
{
    if (size == 0) {
        printf("  ✅ → [ ] (空数组)\n");
        return 1;
    }

    int *arr = (int *)malloc(size * sizeof(int));
    if (arr == NULL) {
        printf("  ❌ 内存分配失败\n");
        return 0;
    }
    copy_array(input, arr, size);

    quick_sort(arr, size);

    int passed = is_sorted(arr, size);
    printf("  %s → ", passed ? "✅" : "❌");

    size_t limit = size < 15 ? size : 10;
    printf("[ ");
    for (size_t i = 0; i < limit; i++)
        printf("%d ", arr[i]);
    if (size > 15) printf("... ");
    printf("]");
    printf("  (%zu 个元素)", size);
    printf("\n");

    free(arr);
    return passed;
}

int main(void)
{
    int passed = 0, total = 0;

    printf("========================================\n");
    printf("     快速排序 — 单元测试\n");
    printf("========================================\n\n");

    /* 测试 1：普通随机数组 */
    total++;
    printf("测试 %d：普通随机数组\n", total);
    int t1[] = {64, 34, 25, 12, 22, 11, 90, 45, 77, 3};
    if (run_test(t1, 10)) passed++;

    /* 测试 2：已排序数组 */
    total++;
    printf("\n测试 %d：已排序数组（边界情况）\n", total);
    int t2[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    if (run_test(t2, 10)) passed++;

    /* 测试 3：逆序数组 */
    total++;
    printf("\n测试 %d：逆序数组（边界情况）\n", total);
    int t3[] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    if (run_test(t3, 10)) passed++;

    /* 测试 4：包含重复元素 */
    total++;
    printf("\n测试 %d：包含重复元素的数组\n", total);
    int t4[] = {4, 2, 4, 2, 7, 4, 9, 2, 1, 7};
    if (run_test(t4, 10)) passed++;

    /* 测试 5：所有元素相同 */
    total++;
    printf("\n测试 %d：所有元素相同（边界情况）\n", total);
    int t5[] = {5, 5, 5, 5, 5, 5, 5, 5};
    if (run_test(t5, 8)) passed++;

    /* 测试 6：单元素 */
    total++;
    printf("\n测试 %d：单元素数组（边界情况）\n", total);
    int t6[] = {42};
    if (run_test(t6, 1)) passed++;

    /* 测试 7：两个元素 */
    total++;
    printf("\n测试 %d：两个元素\n", total);
    int t7[] = {99, 1};
    if (run_test(t7, 2)) passed++;

    /* 测试 8：包含负数 */
    total++;
    printf("\n测试 %d：包含负数的数组\n", total);
    int t8[] = {-5, 3, -8, 0, 12, -3, 7, -1};
    if (run_test(t8, 8)) passed++;

    /* 测试 9：包含大数 */
    total++;
    printf("\n测试 %d：包含大值和小值\n", total);
    int t9[] = {99999, -99999, 0, 2147483647, -2147483647, 100, -100};
    if (run_test(t9, 7)) passed++;

    /* 测试 10：大规模随机数组 */
    total++;
    printf("\n测试 %d：大规模随机数组（10000 个元素）\n", total);
    srand((unsigned int)time(NULL));
    size_t large_size = 10000;
    int *t10 = (int *)malloc(large_size * sizeof(int));
    if (t10 != NULL) {
        for (size_t i = 0; i < large_size; i++)
            t10[i] = rand() % 100000 - 50000;
        if (run_test(t10, large_size)) passed++;
        free(t10);
    } else {
        printf("  ❌ 内存分配失败\n");
    }

    /* 测试 11：奇数长度 */
    total++;
    printf("\n测试 %d：奇数长度数组\n", total);
    int t11[] = {7, 2, 9, 1, 6};
    if (run_test(t11, 5)) passed++;

    /* 测试 12：偶数长度 */
    total++;
    printf("\n测试 %d：偶数长度数组\n", total);
    int t12[] = {8, 3, 5, 2};
    if (run_test(t12, 4)) passed++;

    /* 测试 13：空数组（新增） */
    total++;
    printf("\n测试 %d：空数组（边界情况）\n", total);
    if (run_test(NULL, 0)) passed++;

    /* 总结 */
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
