/*
 * 文件名：symmetric_matrix_compress.cpp
 * 功能：对称矩阵的压缩存储（只存下三角含主对角线）与下标映射
 *
 * 说明：
 *   对称矩阵满足 A[i][j] = A[j][i]。
 *   因此只需要存储下三角（i>=j）的元素即可。
 *
 *   采用 0-based 下标，矩阵规模为 n*n。
 *   将 (i,j) 映射到一维数组 idx 的规则（存下三角，按行展开）：
 *     若 i < j，则先交换 i 与 j（利用对称性）
 *     idx = i*(i+1)/2 + j
 *
 * 输入格式：
 *   n
 *   q
 *   接下来 q 行操作：
 *     set i j x   （设置 A[i][j]=x）
 *     get i j     （输出 A[i][j]）
 *
 * 输出格式：
 *   对 get 输出一个整数；下标越界输出 ERROR。
 */

#include <iostream>
#include <string>
#include <vector>

class SymmetricMatrix {
public:
    /*
     * 功能：构造 n 阶对称矩阵的压缩存储
     * 参数：
     *   n：矩阵阶数
     * 返回值：无
     */
    explicit SymmetricMatrix(int n) : n_(n), data_(static_cast<size_t>(n) * (n + 1) / 2, 0) {}

    /*
     * 功能：设置元素 A[i][j]
     * 参数：
     *   i, j：下标（0-based）
     *   x：新值
     * 返回值：设置成功返回 true；越界返回 false
     */
    bool set(int i, int j, long long x) {
        if (!in_range(i, j)) return false;
        data_[index_of(i, j)] = x;
        return true;
    }

    /*
     * 功能：读取元素 A[i][j]
     * 参数：
     *   i, j：下标（0-based）
     *   out：输出参数，返回元素值
     * 返回值：读取成功返回 true；越界返回 false
     */
    bool get(int i, int j, long long& out) const {
        if (!in_range(i, j)) return false;
        out = data_[index_of(i, j)];
        return true;
    }

private:
    /*
     * 功能：判断下标是否越界
     * 参数：
     *   i, j：下标
     * 返回值：合法返回 true，否则返回 false
     */
    bool in_range(int i, int j) const {
        return 0 <= i && i < n_ && 0 <= j && j < n_;
    }

    /*
     * 功能：把矩阵下标 (i,j) 映射为压缩数组下标
     * 参数：
     *   i, j：下标（0-based）
     * 返回值：压缩数组下标
     */
    size_t index_of(int i, int j) const {
        if (i < j) std::swap(i, j);
        return static_cast<size_t>(i) * (i + 1) / 2 + static_cast<size_t>(j);
    }

    int n_ = 0;
    std::vector<long long> data_;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) return 0;
    if (n <= 0) return 0;

    int q = 0;
    std::cin >> q;

    SymmetricMatrix mat(n);
    for (int k = 0; k < q; ++k) {
        std::string op;
        std::cin >> op;
        if (op == "set") {
            int i = 0, j = 0;
            long long x = 0;
            std::cin >> i >> j >> x;
            if (!mat.set(i, j, x)) std::cout << "ERROR\n";
        } else if (op == "get") {
            int i = 0, j = 0;
            std::cin >> i >> j;
            long long v = 0;
            if (!mat.get(i, j, v)) std::cout << "ERROR\n";
            else std::cout << v << "\n";
        } else {
            std::cout << "ERROR\n";
        }
    }
    return 0;
}

