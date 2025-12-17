/*
 * 文件名：sparse_matrix_triplet.cpp
 * 功能：稀疏矩阵三元组表表示与快速转置（Fast Transpose）
 *
 * 说明：
 *   稀疏矩阵非零元素远少于零元素，常用三元组 (row, col, value) 存储非零项。
 *   快速转置的核心是统计每一列出现的非零项数量，并计算转置后每一列（即原矩阵每一行）
 *   在结果三元组中的起始位置，从而实现线性时间转置。
 *
 * 输入格式：
 *   rows cols terms
 *   接下来 terms 行：r c v    （0-based，下标合法）
 *
 * 输出格式：
 *   输出转置矩阵的三元组表：
 *     cols rows terms
 *     接下来 terms 行：r c v   （按行优先、列次序输出）
 */

#include <iostream>
#include <vector>

struct Triple {
    int r = 0;
    int c = 0;
    long long v = 0;
};

/*
 * 功能：快速转置三元组表
 * 参数：
 *   rows, cols：原矩阵行列数
 *   a：原三元组表（长度为 terms）
 * 返回值：转置后的三元组表
 */
static std::vector<Triple> fast_transpose(int rows, int cols, const std::vector<Triple>& a) {
    int terms = static_cast<int>(a.size());
    std::vector<Triple> b(terms);

    std::vector<int> col_count(cols, 0);
    for (const auto& t : a) {
        ++col_count[t.c];
    }

    std::vector<int> start_pos(cols, 0);
    for (int c = 1; c < cols; ++c) {
        start_pos[c] = start_pos[c - 1] + col_count[c - 1];
    }

    /*
     * 关键步骤：
     *   对于原矩阵的每个三元组 (r,c,v)，在转置矩阵中变为 (c,r,v)。
     *   利用 start_pos[c] 指向“转置结果中行 c”的当前可写入位置，写入后自增。
     */
    for (const auto& t : a) {
        int pos = start_pos[t.c]++;
        b[pos] = Triple{t.c, t.r, t.v};
    }
    return b;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int rows = 0, cols = 0, terms = 0;
    if (!(std::cin >> rows >> cols >> terms)) return 0;
    if (rows < 0 || cols < 0 || terms < 0) return 0;

    std::vector<Triple> a;
    a.reserve(static_cast<size_t>(terms));
    for (int i = 0; i < terms; ++i) {
        Triple t;
        std::cin >> t.r >> t.c >> t.v;
        a.push_back(t);
    }

    std::vector<Triple> b = fast_transpose(rows, cols, a);

    std::cout << cols << " " << rows << " " << terms << "\n";
    for (const auto& t : b) {
        std::cout << t.r << " " << t.c << " " << t.v << "\n";
    }
    return 0;
}

