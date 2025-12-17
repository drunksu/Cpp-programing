/*
 * 文件名：queue_bfs.cpp
 * 功能：队列的典型应用——图的广度优先搜索（BFS）
 *
 * 输入格式：
 *   n m s
 *   接下来 m 行：u v    （无向图边）
 *   约定 1 <= s <= n
 *
 * 输出格式：
 *   输出 BFS 访问序列（从 s 出发），节点编号用空格分隔
 *
 * 说明：
 *   BFS 的核心是“先进先出”的队列，用队列保证按层次推进。
 */

#include <iostream>
#include <vector>

class IntQueue {
public:
    /*
     * 功能：构造循环队列（容量为 n 足够 BFS 使用）
     * 参数：
     *   max_size：容量
     * 返回值：无
     */
    explicit IntQueue(int max_size) : data_(max_size), max_size_(max_size) {}

    /*
     * 功能：判断是否为空
     * 参数：无
     * 返回值：空返回 true，否则返回 false
     */
    bool empty() const { return size_ == 0; }

    /*
     * 功能：入队
     * 参数：
     *   x：元素
     * 返回值：无（BFS 场景容量足够，不考虑失败）
     */
    void push(int x) {
        data_[tail_] = x;
        tail_ = (tail_ + 1) % max_size_;
        ++size_;
    }

    /*
     * 功能：出队
     * 参数：无
     * 返回值：队头元素
     */
    int pop() {
        int v = data_[head_];
        head_ = (head_ + 1) % max_size_;
        --size_;
        return v;
    }

private:
    std::vector<int> data_;
    int max_size_ = 0;
    int head_ = 0;
    int tail_ = 0;
    int size_ = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0, m = 0, s = 0;
    if (!(std::cin >> n >> m >> s)) return 0;

    std::vector<std::vector<int>> g(n + 1);
    for (int i = 0; i < m; ++i) {
        int u = 0, v = 0;
        std::cin >> u >> v;
        if (u < 1 || u > n || v < 1 || v > n) continue;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    std::vector<char> vis(n + 1, 0);
    IntQueue q(n + 5);
    q.push(s);
    vis[s] = 1;

    bool first = true;
    while (!q.empty()) {
        int u = q.pop();
        if (!first) std::cout << ' ';
        first = false;
        std::cout << u;

        for (int v : g[u]) {
            if (!vis[v]) {
                vis[v] = 1;
                q.push(v);
            }
        }
    }
    std::cout << "\n";
    return 0;
}

