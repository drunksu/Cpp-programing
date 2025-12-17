/*
 * 文件名：disjoint_set_union_find.cpp
 * 功能：并查集（Disjoint Set Union / Union-Find）
 *
 * 关键优化：
 *   - 路径压缩：Find 时把沿途结点直接挂到根上
 *   - 按规模合并：Union 时把小集合挂到大集合，避免树退化
 *
 * 输入格式：
 *   n q
 *   接下来 q 行操作：
 *     union a b   合并 a 与 b 所在集合（已在同集合输出 NO，否则 YES）
 *     find x      输出 x 所在集合代表（根）
 *     same a b    判断是否同集合（YES/NO）
 *     size x      输出 x 所在集合大小
 *     count       输出当前集合个数
 *
 * 输出格式：
 *   按操作要求输出；下标越界输出 ERROR。
 */

#include <iostream>
#include <string>
#include <vector>

class DisjointSetUnion {
public:
    /*
     * 功能：构造并查集并初始化为 n 个单元素集合（元素编号 1..n）
     */
    explicit DisjointSetUnion(int n = 0) { reset(n); }

    /*
     * 功能：重置为 n 个单元素集合
     */
    void reset(int n) {
        parent_.assign(static_cast<size_t>(n) + 1, 0);
        size_.assign(static_cast<size_t>(n) + 1, 1);
        set_count_ = n;
        for (int i = 1; i <= n; ++i) parent_[i] = i;
    }

    /*
     * 功能：查找 x 的集合代表（根），并进行路径压缩
     */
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

    /*
     * 功能：合并两个集合（按规模合并）
     * 返回值：合并成功返回 true；原本同集合返回 false
     */
    bool unite(int a, int b) {
        int ra = find(a);
        int rb = find(b);
        if (ra == rb) return false;
        if (size_[ra] < size_[rb]) std::swap(ra, rb);
        parent_[rb] = ra;
        size_[ra] += size_[rb];
        --set_count_;
        return true;
    }

    /*
     * 功能：判断 a 与 b 是否在同一集合
     */
    bool same(int a, int b) { return find(a) == find(b); }

    /*
     * 功能：返回 x 所在集合大小
     */
    int size_of(int x) { return size_[find(x)]; }

    /*
     * 功能：返回当前集合个数
     */
    int set_count() const { return set_count_; }

private:
    std::vector<int> parent_;
    std::vector<int> size_;
    int set_count_ = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0, q = 0;
    if (!(std::cin >> n >> q)) return 0;
    DisjointSetUnion dsu(n);

    for (int i = 0; i < q; ++i) {
        std::string op;
        std::cin >> op;
        if (op == "union") {
            int a = 0, b = 0;
            std::cin >> a >> b;
            if (a < 1 || a > n || b < 1 || b > n) {
                std::cout << "ERROR\n";
                continue;
            }
            std::cout << (dsu.unite(a, b) ? "YES\n" : "NO\n");
        } else if (op == "find") {
            int x = 0;
            std::cin >> x;
            if (x < 1 || x > n) {
                std::cout << "ERROR\n";
                continue;
            }
            std::cout << dsu.find(x) << "\n";
        } else if (op == "same") {
            int a = 0, b = 0;
            std::cin >> a >> b;
            if (a < 1 || a > n || b < 1 || b > n) {
                std::cout << "ERROR\n";
                continue;
            }
            std::cout << (dsu.same(a, b) ? "YES\n" : "NO\n");
        } else if (op == "size") {
            int x = 0;
            std::cin >> x;
            if (x < 1 || x > n) {
                std::cout << "ERROR\n";
                continue;
            }
            std::cout << dsu.size_of(x) << "\n";
        } else if (op == "count") {
            std::cout << dsu.set_count() << "\n";
        } else {
            std::cout << "ERROR\n";
        }
    }
    return 0;
}

