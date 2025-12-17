/*
 * 文件名：critical_path_aoe.cpp
 * 功能：AOE 网关键路径（事件最早/最晚发生时间、活动最早/最晚开始时间）
 *
 * AOE 网约定：
 *   - 顶点表示事件（Event）
 *   - 有向边表示活动（Activity），边权 w 表示活动持续时间
 *   - 图必须为 DAG，否则无法计算关键路径
 *
 * 输入格式：
 *   n m
 *   接下来 m 行：u v w    （活动 u->v，持续时间 w）
 *
 * 输出格式：
 *   若存在环：ERROR
 *   否则：
 *     第一行：总工期 T
 *     第二行：Ve[1..n]（空格分隔）
 *     第三行：Vl[1..n]（空格分隔）
 *     第四行：关键活动条数 k
 *     接下来 k 行：u v e l    （关键活动及其 e、l；按输入边顺序输出）
 *
 * 说明：
 *   - 事件最早时间 Ve：按拓扑序做“最长路”动态规划
 *   - 事件最晚时间 Vl：T 初始化为 Ve 最大值，按逆拓扑序回推最小 Vl
 *   - 活动最早开始 e = Ve[u]，最晚开始 l = Vl[v] - w；若 e==l 为关键活动
 */

#include <iostream>
#include <limits>
#include <vector>

struct Edge {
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

    std::vector<Edge> edges;
    edges.reserve(static_cast<size_t>(m));
    std::vector<std::vector<int>> g(static_cast<size_t>(n) + 1);
    std::vector<int> indeg(static_cast<size_t>(n) + 1, 0);

    for (int i = 0; i < m; ++i) {
        Edge e;
        std::cin >> e.u >> e.v >> e.w;
        if (e.u < 1 || e.u > n || e.v < 1 || e.v > n) continue;
        edges.push_back(e);
        g[e.u].push_back(static_cast<int>(edges.size()) - 1);
        ++indeg[e.v];
    }

    std::vector<int> q;
    q.reserve(static_cast<size_t>(n));
    size_t head = 0;
    for (int i = 1; i <= n; ++i) {
        if (indeg[i] == 0) q.push_back(i);
    }

    std::vector<int> topo;
    topo.reserve(static_cast<size_t>(n));
    while (head < q.size()) {
        int u = q[head++];
        topo.push_back(u);
        for (int ei : g[u]) {
            int v = edges[ei].v;
            --indeg[v];
            if (indeg[v] == 0) q.push_back(v);
        }
    }

    if (static_cast<int>(topo.size()) != n) {
        std::cout << "ERROR\n";
        return 0;
    }

    std::vector<long long> ve(static_cast<size_t>(n) + 1, 0);
    for (int u : topo) {
        for (int ei : g[u]) {
            int v = edges[ei].v;
            long long w = edges[ei].w;
            if (ve[u] + w > ve[v]) ve[v] = ve[u] + w;
        }
    }

    long long T = 0;
    for (int i = 1; i <= n; ++i) if (ve[i] > T) T = ve[i];

    const long long INF = std::numeric_limits<long long>::max() / 4;
    std::vector<long long> vl(static_cast<size_t>(n) + 1, T);
    for (int idx = n - 1; idx >= 0; --idx) {
        int u = topo[idx];
        if (g[u].empty()) continue;
        long long best = INF;
        for (int ei : g[u]) {
            int v = edges[ei].v;
            long long w = edges[ei].w;
            long long cand = vl[v] - w;
            if (cand < best) best = cand;
        }
        if (best != INF) vl[u] = best;
    }

    std::vector<int> critical_idx;
    for (int i = 0; i < static_cast<int>(edges.size()); ++i) {
        const auto& e = edges[i];
        long long ee = ve[e.u];
        long long ll = vl[e.v] - e.w;
        if (ee == ll) critical_idx.push_back(i);
    }

    std::cout << T << "\n";
    for (int i = 1; i <= n; ++i) {
        if (i > 1) std::cout << ' ';
        std::cout << ve[i];
    }
    std::cout << "\n";
    for (int i = 1; i <= n; ++i) {
        if (i > 1) std::cout << ' ';
        std::cout << vl[i];
    }
    std::cout << "\n";

    std::cout << critical_idx.size() << "\n";
    for (int idx : critical_idx) {
        const auto& e = edges[idx];
        long long ee = ve[e.u];
        long long ll = vl[e.v] - e.w;
        std::cout << e.u << " " << e.v << " " << ee << " " << ll << "\n";
    }
    return 0;
}

