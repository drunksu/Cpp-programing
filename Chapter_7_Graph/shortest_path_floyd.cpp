/*
 * 文件名：shortest_path_floyd.cpp
 * 功能：Floyd-Warshall 全源最短路径
 *
 * 说明：
 *   - 使用邻接矩阵，时间复杂度 O(n^3)，适合顶点数较小的情况
 *   - 允许负边，但不能有负环；若检测到负环输出 ERROR
 *
 * 输入格式：
 *   n m directed
 *   接下来 m 行：u v w
 *
 * 输出格式：
 *   若无负环：输出 n 行，每行 n 个值（空格分隔）
 *     不可达输出 INF
 *   若存在负环：
 *     ERROR
 */

#include <iostream>
#include <limits>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0, m = 0, directed = 0;
    if (!(std::cin >> n >> m >> directed)) return 0;
    if (n <= 0) return 0;

    const long long INF = std::numeric_limits<long long>::max() / 4;
    std::vector<std::vector<long long>> dist(static_cast<size_t>(n) + 1, std::vector<long long>(static_cast<size_t>(n) + 1, INF));
    for (int i = 1; i <= n; ++i) dist[i][i] = 0;

    for (int i = 0; i < m; ++i) {
        int u = 0, v = 0;
        long long w = 0;
        std::cin >> u >> v >> w;
        if (u < 1 || u > n || v < 1 || v > n) continue;
        if (w < dist[u][v]) dist[u][v] = w;
        if (!directed && w < dist[v][u]) dist[v][u] = w;
    }

    for (int k = 1; k <= n; ++k) {
        for (int i = 1; i <= n; ++i) {
            if (dist[i][k] >= INF / 2) continue;
            for (int j = 1; j <= n; ++j) {
                if (dist[k][j] >= INF / 2) continue;
                long long nd = dist[i][k] + dist[k][j];
                if (nd < dist[i][j]) dist[i][j] = nd;
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        if (dist[i][i] < 0) {
            std::cout << "ERROR\n";
            return 0;
        }
    }

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (j > 1) std::cout << ' ';
            if (dist[i][j] >= INF / 2) std::cout << "INF";
            else std::cout << dist[i][j];
        }
        std::cout << "\n";
    }
    return 0;
}

