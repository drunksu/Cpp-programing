/*
 * 文件名：array_addressing.cpp
 * 功能：二维数组行优先/列优先存储的地址计算（考试常见考点）
 *
 * 说明：
 *   对二维数组 A[0..rows-1][0..cols-1]，设：
 *     base：A[0][0] 的起始地址（以整数表示）
 *     elem_size：每个元素占用的字节数
 *
 *   行优先（Row-major）地址：
 *     addr = base + ((i * cols + j) * elem_size)
 *
 *   列优先（Column-major）地址：
 *     addr = base + ((j * rows + i) * elem_size)
 *
 * 输入格式：
 *   base elem_size rows cols
 *   q
 *   接下来 q 行：
 *     row i j   （计算行优先地址）
 *     col i j   （计算列优先地址）
 *
 * 输出格式：
 *   对每个查询输出一个整数地址；若下标越界输出 ERROR。
 */

#include <iostream>
#include <string>

/*
 * 功能：检查二维下标合法性
 * 参数：
 *   i, j：下标
 *   rows, cols：维度
 * 返回值：合法返回 true，否则返回 false
 */
static bool in_range(long long i, long long j, long long rows, long long cols) {
    return 0 <= i && i < rows && 0 <= j && j < cols;
}

/*
 * 功能：计算行优先地址
 * 参数：
 *   base：基地址
 *   elem_size：元素字节大小
 *   rows, cols：数组维度
 *   i, j：目标下标
 * 返回值：地址值
 */
static long long addr_row_major(long long base, long long elem_size, long long rows, long long cols,
                                long long i, long long j) {
    return base + ((i * cols + j) * elem_size);
}

/*
 * 功能：计算列优先地址
 * 参数：
 *   base：基地址
 *   elem_size：元素字节大小
 *   rows, cols：数组维度
 *   i, j：目标下标
 * 返回值：地址值
 */
static long long addr_col_major(long long base, long long elem_size, long long rows, long long cols,
                                long long i, long long j) {
    return base + ((j * rows + i) * elem_size);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long base = 0, elem_size = 0, rows = 0, cols = 0;
    if (!(std::cin >> base >> elem_size >> rows >> cols)) return 0;

    int q = 0;
    std::cin >> q;
    for (int k = 0; k < q; ++k) {
        std::string op;
        long long i = 0, j = 0;
        std::cin >> op >> i >> j;

        if (!in_range(i, j, rows, cols)) {
            std::cout << "ERROR\n";
            continue;
        }

        if (op == "row") {
            std::cout << addr_row_major(base, elem_size, rows, cols, i, j) << "\n";
        } else if (op == "col") {
            std::cout << addr_col_major(base, elem_size, rows, cols, i, j) << "\n";
        } else {
            std::cout << "ERROR\n";
        }
    }
    return 0;
}

