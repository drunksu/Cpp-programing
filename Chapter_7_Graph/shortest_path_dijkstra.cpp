/*
 * 文件名：shortest_path_dijkstra.cpp
 * 功能：Dijkstra 单源最短路径（非负权）
 *
 * 说明：
 *   - 使用邻接表 + 优先队列（小根堆），时间复杂度 O((n+m)log n)
 *   - 仅适用于边权非负；若输入包含负边权，输出 ERROR
 *
 * 输入格式：
 *   n m directed s
 *   接下来 m 行：u v w    （directed=0 表示无向边；directed=1 表示有向边 u->v）
 *
 * 输出格式：
 *   一行输出 n 个值：
 *     dist[1] dist[2] ... dist[n]
 *   不可达输出 INF
 */

#include <iostream>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

struct Edge {
    int to = 0;
    long long w = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0, m = 0, directed = 0, s = 0;
    if (!(std::cin >> n >> m >> directed >> s)) return 0;
    if (n <= 0) return 0;

    std::vector<std::vector<Edge>> g(static_cast<size_t>(n) + 1);
    g.reserve(static_cast<size_t>(n) + 1);

    bool has_negative = false;
    for (int i = 0; i < m; ++i) {
        int u = 0, v = 0;
        long long w = 0;
        std::cin >> u >> v >> w;
        if (w < 0) has_negative = true;
        if (u < 1 || u > n || v < 1 || v > n) continue;
        g[u].push_back({v, w});
        if (!directed) g[v].push_back({u, w});
    }
    if (has_negative) {
        std::cout << "ERROR\n";
        return 0;
    }

    const long long INF = std::numeric_limits<long long>::max() / 4;
    std::vector<long long> dist(static_cast<size_t>(n) + 1, INF);
    std::vector<int> vis(static_cast<size_t>(n) + 1, 0);

    using P = std::pair<long long, int>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;

    if (s >= 1 && s <= n) {
        dist[s] = 0;
        pq.push({0, s});
    }

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (vis[u]) continue;
        vis[u] = 1;
        if (d != dist[u]) continue;
        for (const auto& e : g[u]) {
            if (dist[u] + e.w < dist[e.to]) {
                dist[e.to] = dist[u] + e.w;
                pq.push({dist[e.to], e.to});
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        if (i > 1) std::cout << ' ';
        if (dist[i] >= INF / 2) std::cout << "INF";
        else std::cout << dist[i];
    }
    std::cout << "\n";
    return 0;
}

