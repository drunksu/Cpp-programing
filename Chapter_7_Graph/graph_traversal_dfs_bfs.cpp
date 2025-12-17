/*
 * 文件名：graph_traversal_dfs_bfs.cpp
 * 功能：图的 DFS 与 BFS 遍历（对不连通图输出遍历森林）
 *
 * 约定：
 *   - 顶点编号为 1..n
 *   - 图可为无向或有向；遍历按邻接点编号升序访问
 *
 * 输入格式：
 *   n m directed
 *   接下来 m 行：u v        （directed=0 表示无向边 u-v；directed=1 表示有向边 u->v）
 *
 * 输出格式：
 *   一行：DFS（递归）遍历森林序列（空格分隔）
 *   一行：DFS（非递归）遍历森林序列（空格分隔）
 *   一行：BFS 遍历森林序列（空格分隔）
 *
 * 说明：
 *   - “遍历森林”规则：从 1..n 依次作为起点，若未访问则启动一次 DFS/BFS
 */

#include <algorithm>
#include <iostream>
#include <vector>

static void dfs_recursive(int u, const std::vector<std::vector<int>>& g, std::vector<int>& vis, std::vector<int>& out) {
    vis[u] = 1;
    out.push_back(u);
    for (int v : g[u]) {
        if (!vis[v]) dfs_recursive(v, g, vis, out);
    }
}

static std::vector<int> dfs_forest_recursive(const std::vector<std::vector<int>>& g) {
    int n = static_cast<int>(g.size()) - 1;
    std::vector<int> vis(static_cast<size_t>(n) + 1, 0);
    std::vector<int> out;
    out.reserve(static_cast<size_t>(n));
    for (int i = 1; i <= n; ++i) {
        if (!vis[i]) dfs_recursive(i, g, vis, out);
    }
    return out;
}

static std::vector<int> dfs_forest_iterative(const std::vector<std::vector<int>>& g) {
    int n = static_cast<int>(g.size()) - 1;
    std::vector<int> vis(static_cast<size_t>(n) + 1, 0);
    std::vector<int> out;
    out.reserve(static_cast<size_t>(n));

    std::vector<int> st;
    st.reserve(static_cast<size_t>(n));

    for (int start = 1; start <= n; ++start) {
        if (vis[start]) continue;
        st.push_back(start);
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            if (vis[u]) continue;
            vis[u] = 1;
            out.push_back(u);
            for (int i = static_cast<int>(g[u].size()) - 1; i >= 0; --i) {
                int v = g[u][i];
                if (!vis[v]) st.push_back(v);
            }
        }
    }
    return out;
}

static std::vector<int> bfs_forest(const std::vector<std::vector<int>>& g) {
    int n = static_cast<int>(g.size()) - 1;
    std::vector<int> vis(static_cast<size_t>(n) + 1, 0);
    std::vector<int> out;
    out.reserve(static_cast<size_t>(n));

    std::vector<int> q;
    q.reserve(static_cast<size_t>(n));
    size_t head = 0;

    for (int start = 1; start <= n; ++start) {
        if (vis[start]) continue;
        q.clear();
        head = 0;
        q.push_back(start);
        vis[start] = 1;
        while (head < q.size()) {
            int u = q[head++];
            out.push_back(u);
            for (int v : g[u]) {
                if (!vis[v]) {
                    vis[v] = 1;
                    q.push_back(v);
                }
            }
        }
    }
    return out;
}

static void print_seq(const std::vector<int>& seq) {
    for (size_t i = 0; i < seq.size(); ++i) {
        if (i) std::cout << ' ';
        std::cout << seq[i];
    }
    std::cout << "\n";
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0, m = 0, directed = 0;
    if (!(std::cin >> n >> m >> directed)) return 0;
    if (n <= 0) return 0;

    std::vector<std::vector<int>> g(static_cast<size_t>(n) + 1);
    for (int i = 0; i < m; ++i) {
        int u = 0, v = 0;
        std::cin >> u >> v;
        if (u < 1 || u > n || v < 1 || v > n) continue;
        g[u].push_back(v);
        if (!directed) g[v].push_back(u);
    }
    for (int i = 1; i <= n; ++i) std::sort(g[i].begin(), g[i].end());

    print_seq(dfs_forest_recursive(g));
    print_seq(dfs_forest_iterative(g));
    print_seq(bfs_forest(g));
    return 0;
}

