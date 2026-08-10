# =============================================
#  Sort Project Makefile
# =============================================

CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -pedantic -O2
LDFLAGS =

# 测试模式下定义 TEST 宏，同时链接所有排序源文件
TEST_CFLAGS  = $(CFLAGS) -DTEST
TEST_DEPS    = sort.h

# 每个排序算法可单独编译测试
TESTS = test_quick test_merge test_heap test_bubble

.PHONY: all clean test $(TESTS)

all: test

# 单独编译测试某个算法
test_quick: quicksort.c $(TEST_DEPS)
	$(CC) $(TEST_CFLAGS) -o $@ quicksort.c
	./$@

test_merge: merge_sort.c $(TEST_DEPS)
	$(CC) $(TEST_CFLAGS) -o $@ merge_sort.c
	./$@

test_heap: heap_sort.c $(TEST_DEPS)
	$(CC) $(TEST_CFLAGS) -o $@ heap_sort.c
	./$@

test_bubble: bubble_sort.c $(TEST_DEPS)
	$(CC) $(TEST_CFLAGS) -o $@ bubble_sort.c
	./$@

# 快速排序完整单元测试（与 test_quicksort.o 链接）
test_quicksort: test_quicksort.c quicksort.c $(TEST_DEPS)
	$(CC) $(CFLAGS) -o $@ test_quicksort.c quicksort.c
	./$@

# 运行所有测试
test: $(TESTS) test_quicksort
	@echo ""
	@echo "============================================"
	@echo "  全部测试完成"
	@echo "============================================"

# 清理编译产物
clean:
	rm -f $(TESTS) test_quicksort *.o *.exe
