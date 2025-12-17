/*
 * 文件名：triangular_matrix_compress.cpp
 * 功能：三角矩阵压缩存储（上三角/下三角）与下标映射
 *
 * 说明：
 *   对于 n*n 的上三角矩阵（i<=j）或下三角矩阵（i>=j），可只存储有效三角区域。
 *   本文件实现两种压缩方式：
 *     - LOWER：存下三角（含主对角线），按行展开
 *       idx = i*(i+1)/2 + j        (i>=j)
 *     - UPPER：存上三角（含主对角线），按行展开
 *       idx = sum_{r=0}^{i-1}(n-r) + (j-i) = i*(2n-i+1)/2 + (j-i)   (i<=j)
 *
 * 输入格式：
 *   type n
 *   其中 type 为 LOWER 或 UPPER
 *   q
 *   接下来 q 行：
 *     set i j x
 *     get i j
 *
 * 输出格式：
 *   对 get 输出一个整数：
 *     - 若 (i,j) 落在存储三角区域，输出其值
 *     - 若 (i,j) 不在三角区域，输出 0
 *   下标越界输出 ERROR。
 */

#include <iostream>
#include <string>
#include <vector>

class TriangularMatrix {
public:
    enum Type { LOWER, UPPER };

    /*
     * 功能：构造三角矩阵压缩存储
     * 参数：
     *   type：LOWER 或 UPPER
     *   n：矩阵阶数
     * 返回值：无
     */
    TriangularMatrix(Type type, int n) : type_(type), n_(n), data_(static_cast<size_t>(n) * (n + 1) / 2, 0) {}

    /*
     * 功能：设置元素 A[i][j]
     * 参数：
     *   i, j：下标（0-based）
     *   x：新值
     * 返回值：成功返回 true；越界返回 false
     */
    bool set(int i, int j, long long x) {
        if (!in_range(i, j)) return false;
        if (!in_triangle(i, j)) return true;
        data_[index_of(i, j)] = x;
        return true;
    }

    /*
     * 功能：读取元素 A[i][j]
     * 参数：
     *   i, j：下标（0-based）
     *   out：输出参数
     * 返回值：成功返回 true；越界返回 false
     */
    bool get(int i, int j, long long& out) const {
        if (!in_range(i, j)) return false;
        if (!in_triangle(i, j)) {
            out = 0;
            return true;
        }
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
     * 功能：判断 (i,j) 是否属于三角存储区域
     * 参数：
     *   i, j：下标
     * 返回值：属于返回 true，否则返回 false
     */
    bool in_triangle(int i, int j) const {
        if (type_ == LOWER) return i >= j;
        return i <= j;
    }

    /*
     * 功能：将 (i,j) 映射到压缩数组下标
     * 参数：
     *   i, j：下标（0-based，且保证在三角区域内）
     * 返回值：压缩数组下标
     */
    size_t index_of(int i, int j) const {
        if (type_ == LOWER) {
            return static_cast<size_t>(i) * (i + 1) / 2 + static_cast<size_t>(j);
        }
        long long prefix = static_cast<long long>(i) * (2LL * n_ - i + 1) / 2;
        return static_cast<size_t>(prefix + (j - i));
    }

    Type type_;
    int n_ = 0;
    std::vector<long long> data_;
};

static bool parse_type(const std::string& s, TriangularMatrix::Type& out) {
    if (s == "LOWER") {
        out = TriangularMatrix::LOWER;
        return true;
    }
    if (s == "UPPER") {
        out = TriangularMatrix::UPPER;
        return true;
    }
    return false;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string type_str;
    int n = 0;
    if (!(std::cin >> type_str >> n)) return 0;
    if (n <= 0) return 0;

    TriangularMatrix::Type type;
    if (!parse_type(type_str, type)) return 0;

    int q = 0;
    std::cin >> q;

    TriangularMatrix mat(type, n);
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

