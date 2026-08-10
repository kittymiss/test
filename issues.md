# Dev 分支代码审查报告

> 审查日期：2026-08-10  
> 审查范围：`dev` 分支全部 5 个 C 源文件

---

## 问题汇总

| 严重度 | 数量 |
|--------|------|
| 🔴 严重 | 3 |
| 🟡 警告 | 6 |
| 🟢 建议 | 5 |

---

## 🔴 严重

### 1. `merge_sort.c` — malloc 返回值未检查，分配失败会直接崩溃

**文件**: `merge_sort.c:21-22`  
**问题**: `malloc` 返回的 `L` 和 `R` 指针没有做 NULL 检查就直接写入，内存不足时发生空指针解引用导致段错误。

```c
// 当前代码
int *L = (int *)malloc(n1 * sizeof(int));
int *R = (int *)malloc(n2 * sizeof(int));
// 直接使用 L[i] = ...  ← 如果 malloc 返回 NULL 则崩溃
```

**建议**: 在 `malloc` 之后加入 NULL 检查，失败时释放已分配的内存并优雅返回。

---

### 2. `test_quicksort.c` — 与 `quicksort.c` 代码完全重复

**文件**: `test_quicksort.c:7-32` vs `quicksort.c:6-39`  
**问题**: 测试文件把 `swap`、`partition`、`quickSort` 完整复制了一遍，而不是 `#include` 或链接原文件。任何对 `quicksort.c` 的修改都需要同步到测试文件，极易产生不一致。

```
quicksort.c:        swap / partition / quickSort / printArray / main
test_quicksort.c:   swap / partition / quickSort / printArray / ...  ← 全部重复
```

**建议**: 将公共接口提取到 `sort.h`，测试文件只 `#include` 声明并链接 `quicksort.o`。

---

### 3. `quicksort.c` — `main()` 无条件编译，无法与其他文件链接

**文件**: `quicksort.c:50-63`  
**问题**: 其他三个文件 (`merge_sort.c`, `heap_sort.c`, `bubble_sort.c`) 使用 `#ifdef TEST` 保护 `main()`，而 `quicksort.c` 直接写了 `int main()`。当尝试把多个 `.c` 文件编译为一个可执行文件时，会出现 `main` 重复定义的链接错误。

```c
// quicksort.c — 没有 #ifdef TEST 保护
int main() {   // ← 始终编译，链接冲突
    ...
}
```

**建议**: 统一使用 `#ifdef TEST` 保护所有 `main()` 函数。

---

## 🟡 警告

### 4. 函数命名风格不一致

| 文件 | 函数名 | 风格 |
|------|--------|------|
| `quicksort.c` | `quickSort`, `printArray` | camelCase |
| `merge_sort.c` | `merge_sort`, `merge_sort_recursive` | snake_case |
| `heap_sort.c` | `heap_sort`, `heapify` | snake_case |
| `bubble_sort.c` | `bubble_sort` | snake_case |

**建议**: 统一为 `snake_case`（C 语言惯例）。

---

### 5. `heap_sort.c` — `heapify` 使用递归，大数据量时可能栈溢出

**文件**: `heap_sort.c:38`  
**问题**: `heapify` 在 `largest != root` 时递归调用自身。对于深度很大的堆（如百万级元素的退化情况），递归深度可能超过栈空间限制。

```c
if (largest != root) {
    swap(&arr[root], &arr[largest]);
    heapify(arr, n, largest);   // 尾递归，可改写为循环
}
```

**建议**: 改写为 `while` 循环迭代实现，消除递归开销和栈溢出风险。

---

### 6. `quicksort.c` — 始终选最右元素为 pivot，已排序/逆序输入退化为 O(n²)

**文件**: `quicksort.c:16`  
**问题**: 固定选取 `arr[high]` 作为基准值，当输入已排序或逆序时，每次分区极不均匀，时间复杂度退化为 O(n²)，且递归深度达到 O(n)，可能栈溢出。

```c
int pivot = arr[high];   // 固定选最右 → 已排序输入 = 最差情况
```

**建议**: 引入三数取中法（median-of-three）或随机 pivot 选取。`<time.h>` 已包含但未使用。

---

### 7. 所有排序函数缺少 `arr == NULL` 参数校验

**文件**: 全部 4 个排序文件  
**问题**: 所有 `*_sort(arr, n)` 函数都没有检查 `arr == NULL`。调用方传入 NULL 指针将直接解引用崩溃。

**建议**: 在公开接口入口处加入断言或提前返回：

```c
void merge_sort(int arr[], int n) {
    if (arr == NULL || n <= 1) return;
    ...
}
```

---

### 8. `merge_sort.c` — `swap` 函数未定义但未被使用

**文件**: `merge_sort.c`  
**问题**: `merge_sort.c` 中没有定义 `swap`，而 `heap_sort.c` 和 `bubble_sort.c` 各自的 `swap` 是 `static` 的。目前每个文件各写各的 `swap`，有三个重复实现。

**建议**: 将 `swap` 放入公共头文件 `sort.h` 作为 `static inline` 函数。

---

### 9. 缺少头文件、Makefile 和 `.gitignore`

**问题**: 项目完全没有：
- **头文件** — 没有对外声明排序函数接口
- **Makefile** — 无法一键编译
- **`.gitignore`** — 编译产物（`.o`, `.exe`）可能被误提交

**建议**: 创建 `sort.h`（声明公共接口）、`Makefile`（编译规则）、`.gitignore`（忽略编译产物）。

---

## 🟢 建议

### 10. `bubble_sort.c` — `#include <stdio.h>` 无条件包含

**文件**: `bubble_sort.c:11`  
**问题**: `stdio.h` 只在 `#ifdef TEST` 的 `main()` 中使用，却无条件包含，略微增加编译时间。

**建议**: 将 `#include <stdio.h>` 移入 `#ifdef TEST` 块内。`merge_sort.c` 和 `heap_sort.c` 也有同样问题。

---

### 11. 所有函数使用 `int` 作为大小类型，不够语义化

**文件**: 全部文件  
**问题**: 数组大小和索引全部使用 `int`。语义上 `size_t` 更正确，能表达更大的范围且符合 C 标准库惯例（`sizeof` 的返回类型）。

```c
void quickSort(int arr[], int low, int high);  // int → size_t
```

**建议**: 将大小参数改为 `size_t`。

---

### 12. `test_quicksort.c` — 空数组 `size == 0` 未测试

**文件**: `test_quicksort.c:65-91`  
**问题**: `runTest` 中对 `size == 0` 时的处理不明确——`quickSort(arr, 0, -1)` 虽因为 `low < high` 为假而安全返回，但属于契约不清。测试用例也没有覆盖空数组边界。

**建议**: 为所有排序函数添加空数组 (`size=0`) 边界测试。

---

### 13. 过度注释与头重脚轻

**文件**: `merge_sort.c:1-8`, `heap_sort.c:1-9`, `bubble_sort.c:1-8`  
**问题**: 文件头注释描述了时间复杂度、稳定性等信息，这些属于 API 文档范畴，更适合放在头文件或 README。算法细节（如"下沉操作"）属于实现注释，位置合适。

**建议**: 将公共文档内容迁移到头文件中，源码只保留实现注释。

---

### 14. 缺少泛型排序支持

**文件**: 全部  
**问题**: 所有排序函数仅支持 `int[]`。实际项目中通常需要对任意类型排序。`qsort` 使用 `void*` + 函数指针实现了泛型，本项目可作为改进方向。

**建议**: 短期不需要改；如果项目扩展，可参考 `stdlib.h` 中 `qsort` 的泛型设计。

---

## 审查结论

| 维度 | 评价 |
|------|------|
| 算法正确性 | ✅ 四种排序逻辑无误 |
| 工程结构 | ❌ 无头文件、无构建系统、代码重复 |
| 边界处理 | ⚠️ malloc 失败未处理、NULL 未校验 |
| 代码一致性 | ⚠️ 命名风格混杂、`static` 使用不一致 |
| 测试覆盖 | ⚠️ 仅快排有较完整测试，其余三种仅一个简单用例 |

**优先修复顺序**: ① → ② → ③ → ⑤ → ⑨ → ④
