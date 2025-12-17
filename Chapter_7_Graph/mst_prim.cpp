/*
 * 文件名：mst_prim.cpp
 * 功能：Prim 算法构造无向连通网的最小生成树（MST）
 *
 * 说明：
 *   - Prim 从“顶点”出发，适合稠密图；本实现使用邻接矩阵 O(n^2)
 *   - 若图不连通，无法生成 MST，输出 ERROR
 *
 * 输入格式：
 *   n m
 *   接下来 m 行：u v w    （无向边 u-v，权值 w）
 *
 * 输出格式：
 *   若存在 MST：
 *     第一行：MST 总权值
 *     接下来 n-1 行：u v w    （MST 的边，按加入顺序输出；u 为新加入点，v 为其父）
 *   否则输出：
 *     ERROR
 */

#include <iostream>
#include <limits>
#include <vector>

struct EdgeOut {
    int u = 0;
    int v = 0;
    long long w = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0, m = 0;
    if (!(std::cin >> n >> m)) return 0;
    if (n <= 0) return 0;

    const long long INF = std::numeric_limits<long long>::max() / 4;
    std::vector<std::vector<long long>> w(static_cast<size_t>(n) + 1, std::vector<long long>(static_cast<size_t>(n) + 1, INF));
    for (int i = 1; i <= n; ++i) w[i][i] = 0;

    for (int i = 0; i < m; ++i) {
        int u = 0, v = 0;
        long long c = 0;
        std::cin >> u >> v >> c;
        if (u < 1 || u > n || v < 1 || v > n) continue;
        if (c < w[u][v]) {
            w[u][v] = c;
            w[v][u] = c;
        }
    }

    std::vector<long long> low(static_cast<size_t>(n) + 1, INF);
    std::vector<int> parent(static_cast<size_t>(n) + 1, -1);
    std::vector<int> in_mst(static_cast<size_t>(n) + 1, 0);

    int start = 1;
    low[start] = 0;
    long long total = 0;
    std::vector<EdgeOut> edges;
    edges.reserve(static_cast<size_t>(n > 0 ? n - 1 : 0));

    for (int iter = 1; iter <= n; ++iter) {
        int u = -1;
        long long best = INF;
        for (int i = 1; i <= n; ++i) {
            if (!in_mst[i] && low[i] < best) {
                best = low[i];
                u = i;
            }
        }
        if (u == -1 || best == INF) {
            std::cout << "ERROR\n";
            return 0;
        }

        in_mst[u] = 1;
        total += best;
        if (parent[u] != -1) edges.push_back({u, parent[u], best});

        for (int v = 1; v <= n; ++v) {
            if (!in_mst[v] && w[u][v] < low[v]) {
                low[v] = w[u][v];
                parent[v] = u;
            }
        }
    }

    std::cout << total << "\n";
    for (const auto& e : edges) std::cout << e.u << " " << e.v << " " << e.w << "\n";
    return 0;
}

