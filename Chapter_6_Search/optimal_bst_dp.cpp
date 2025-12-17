/*
 * 文件名：optimal_bst_dp.cpp
 * 功能：最优二叉搜索树（Optimal BST, OBST）动态规划求解
 *
 * 问题定义（教材常用形式）：
 *   - 有 n 个有序关键字 k1..kn
 *   - 成功查找概率：p1..pn（查找到 ki 的概率）
 *   - 失败查找概率：q0..qn（落在 (k0,k1), (k1,k2), ... , (kn,kn+1) 的概率）
 * 目标：
 *   构造 BST 使期望搜索代价（比较次数期望）最小。
 *
 * 输入格式：
 *   n
 *   p1 p2 ... pn
 *   q0 q1 ... qn
 *
 * 输出格式：
 *   第一行：最小期望代价（6 位小数）
 *   第二行：最优 BST 的根下标先序序列（用 1..n 表示关键字下标；n=0 输出 EMPTY）
 *
 * 算法说明：
 *   - 使用经典 DP：e[i][j] 表示 ki..kj 的最小期望代价，w[i][j] 为概率和
 *   - root[i][j] 记录最优根 r
 *   - 使用 Knuth 优化缩小根的枚举范围
 */

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

/*
 * 功能：根据 root[][] 输出最优 BST 的先序序列（输出根下标）
 */
static void preorder_build(int i, int j, const std::vector<std::vector<int>>& root, std::vector<int>& out) {
    if (i > j) return;
    int r = root[i][j];
    if (r <= 0) return;
    out.push_back(r);
    preorder_build(i, r - 1, root, out);
    preorder_build(r + 1, j, root, out);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) return 0;
    if (n < 0) return 0;

    std::vector<double> p(static_cast<size_t>(n) + 1, 0.0);
    std::vector<double> q(static_cast<size_t>(n) + 1, 0.0);

    for (int i = 1; i <= n; ++i) std::cin >> p[i];
    for (int i = 0; i <= n; ++i) std::cin >> q[i];

    std::vector<std::vector<double>> e(static_cast<size_t>(n) + 2, std::vector<double>(static_cast<size_t>(n) + 1, 0.0));
    std::vector<std::vector<double>> w(static_cast<size_t>(n) + 2, std::vector<double>(static_cast<size_t>(n) + 1, 0.0));
    std::vector<std::vector<int>> root(static_cast<size_t>(n) + 2, std::vector<int>(static_cast<size_t>(n) + 1, 0));

    for (int i = 1; i <= n + 1; ++i) {
        e[i][i - 1] = q[i - 1];
        w[i][i - 1] = q[i - 1];
    }

    const double inf = 1e100;
    for (int len = 1; len <= n; ++len) {
        for (int i = 1; i + len - 1 <= n; ++i) {
            int j = i + len - 1;
            e[i][j] = inf;
            w[i][j] = w[i][j - 1] + p[j] + q[j];
            int start = i;
            int end = j;
            if (root[i][j - 1] != 0 && root[i + 1][j] != 0) {
                start = root[i][j - 1];
                end = root[i + 1][j];
            }
            if (start < i) start = i;
            if (end > j) end = j;
            for (int r = start; r <= end; ++r) {
                double val = e[i][r - 1] + e[r + 1][j] + w[i][j];
                if (val < e[i][j]) {
                    e[i][j] = val;
                    root[i][j] = r;
                }
            }
        }
    }

    std::cout << std::fixed << std::setprecision(6) << e[1][n] << "\n";
    if (n == 0) {
        std::cout << "EMPTY\n";
        return 0;
    }
    std::vector<int> pre;
    preorder_build(1, n, root, pre);
    for (size_t i = 0; i < pre.size(); ++i) {
        if (i) std::cout << ' ';
        std::cout << pre[i];
    }
    std::cout << "\n";
    return 0;
}
