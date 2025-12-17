/*
 * 文件名：mst_kruskal.cpp
 * 功能：Kruskal 算法构造无向连通网的最小生成树（MST）
 *
 * 说明：
 *   - Kruskal 从“边”出发，适合稀疏图；核心是按权值排序 + 并查集判环
 *   - 若图不连通，无法生成 MST，输出 ERROR
 *
 * 输入格式：
 *   n m
 *   接下来 m 行：u v w    （无向边 u-v，权值 w）
 *
 * 输出格式：
 *   若存在 MST：
 *     第一行：MST 总权值
 *     接下来 n-1 行：u v w    （MST 边，按选择顺序输出）
 *   否则输出：
 *     ERROR
 */

#include <algorithm>
#include <iostream>
#include <vector>

struct Edge {
    int u = 0;
    int v = 0;
    long long w = 0;
};

class DisjointSetUnion {
public:
    explicit DisjointSetUnion(int n) {
        parent_.assign(static_cast<size_t>(n) + 1, 0);
        size_.assign(static_cast<size_t>(n) + 1, 1);
        for (int i = 1; i <= n; ++i) parent_[i] = i;
    }

    int find(int x) {
        int r = x;
        while (parent_[r] != r) r = parent_[r];
        while (parent_[x] != x) {
            int p = parent_[x];
            parent_[x] = r;
            x = p;
        }
        return r;
    }

    bool unite(int a, int b) {
        int ra = find(a);
        int rb = find(b);
        if (ra == rb) return false;
        if (size_[ra] < size_[rb]) std::swap(ra, rb);
        parent_[rb] = ra;
        size_[ra] += size_[rb];
        return true;
    }

private:
    std::vector<int> parent_;
    std::vector<int> size_;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0, m = 0;
    if (!(std::cin >> n >> m)) return 0;
    if (n <= 0) return 0;

    std::vector<Edge> edges;
    edges.reserve(static_cast<size_t>(m));
    for (int i = 0; i < m; ++i) {
        Edge e;
        std::cin >> e.u >> e.v >> e.w;
        if (e.u < 1 || e.u > n || e.v < 1 || e.v > n) continue;
        edges.push_back(e);
    }

    std::sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        if (a.w != b.w) return a.w < b.w;
        if (a.u != b.u) return a.u < b.u;
        return a.v < b.v;
    });

    DisjointSetUnion dsu(n);
    long long total = 0;
    std::vector<Edge> chosen;
    chosen.reserve(static_cast<size_t>(n > 0 ? n - 1 : 0));

    for (const auto& e : edges) {
        if (static_cast<int>(chosen.size()) == n - 1) break;
        if (dsu.unite(e.u, e.v)) {
            chosen.push_back(e);
            total += e.w;
        }
    }

    if (static_cast<int>(chosen.size()) != n - 1) {
        std::cout << "ERROR\n";
        return 0;
    }

    std::cout << total << "\n";
    for (const auto& e : chosen) std::cout << e.u << " " << e.v << " " << e.w << "\n";
    return 0;
}

