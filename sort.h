/**
 * sort.h — 排序算法公共接口
 *
 * 提供四种排序算法的声明及共享工具函数。
 *
 * 算法概览：
 * ┌──────────────┬──────────────┬──────────┬──────────┐
 * │ 算法         │ 时间复杂度   │ 空间     │ 稳定性   │
 * ├──────────────┼──────────────┼──────────┼──────────┤
 * │ quick_sort   │ O(n log n)*  │ O(log n) │ 不稳定   │
 * │ merge_sort   │ O(n log n)   │ O(n)     │ 稳定     │
 * │ heap_sort    │ O(n log n)   │ O(1)     │ 不稳定   │
 * │ bubble_sort  │ O(n²)        │ O(1)     │ 稳定     │
 * └──────────────┴──────────────┴──────────┴──────────┘
 * * 三数取中法避免退化，最坏 O(n²) 概率极低
 */

#ifndef SORT_H
#define SORT_H

#include <stddef.h>   /* size_t */

/* 交换两个整数的值 */
static inline void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

/* ---- 排序接口 ---- */

void quick_sort(int arr[], size_t n);
void merge_sort(int arr[], size_t n);
void heap_sort(int arr[], size_t n);
void bubble_sort(int arr[], size_t n);

#endif /* SORT_H */
