/*
 * 文件名：topological_sort_aov.cpp
 * 功能：AOV 网（有向无环图 DAG）的拓扑排序
 *
 * 说明：
 *   - 使用 Kahn 算法（入度为 0 的点入队）
 *   - 为便于考试/对比，本实现用小根堆保证输出字典序最小的拓扑序列
 *   - 若图中存在环，无法拓扑排序，输出 ERROR
 *
 * 输入格式：
 *   n m
 *   接下来 m 行：u v   （有向边 u->v）
 *
 * 输出格式：
 *   若可拓扑排序：一行输出 n 个顶点（空格分隔）
 *   否则：ERROR
 */

#include <iostream>
#include <queue>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0, m = 0;
    if (!(std::cin >> n >> m)) return 0;
    if (n <= 0) return 0;

    std::vector<std::vector<int>> g(static_cast<size_t>(n) + 1);
    std::vector<int> indeg(static_cast<size_t>(n) + 1, 0);
    for (int i = 0; i < m; ++i) {
        int u = 0, v = 0;
        std::cin >> u >> v;
        if (u < 1 || u > n || v < 1 || v > n) continue;
        g[u].push_back(v);
        ++indeg[v];
    }

    std::priority_queue<int, std::vector<int>, std::greater<int>> pq;
    for (int i = 1; i <= n; ++i) {
        if (indeg[i] == 0) pq.push(i);
    }

    std::vector<int> order;
    order.reserve(static_cast<size_t>(n));
    while (!pq.empty()) {
        int u = pq.top();
        pq.pop();
        order.push_back(u);
        for (int v : g[u]) {
            --indeg[v];
            if (indeg[v] == 0) pq.push(v);
        }
    }

    if (static_cast<int>(order.size()) != n) {
        std::cout << "ERROR\n";
        return 0;
    }

    for (int i = 0; i < n; ++i) {
        if (i) std::cout << ' ';
        std::cout << order[i];
    }
    std::cout << "\n";
    return 0;
}

