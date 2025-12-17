/*
 * 文件名：red_black_tree_insert.cpp
 * 功能：红黑树（Red-Black Tree）插入与查找示例（含插入修复：变色 + 旋转）
 *
 * 红黑树性质（常考）：
 *   1) 结点非红即黑
 *   2) 根为黑
 *   3) 叶子 NIL（哨兵）为黑
 *   4) 红结点的两个孩子为黑（无相邻红）
 *   5) 任一结点到其所有 NIL 后代路径包含相同数目的黑结点（黑高相等）
 *
 * 说明：
 *   - 使用一个共享的 nil 哨兵结点，避免大量空指针判断
 *   - 本文件实现：insert/find/inorder/black_height
 *
 * 输入格式：
 *   q
 *   接下来 q 行操作：
 *     insert x       插入（YES/NO）
 *     find x         查找（YES/NO comparisons）
 *     inorder        输出中序序列（升序；空树输出 EMPTY）
 *     black_height   输出从根沿最左路径计算得到的黑高
 *
 * 输出格式：
 *   按操作要求输出。
 */

#include <iostream>
#include <string>
#include <vector>

enum class Color { Red, Black };

struct Node {
    long long key = 0;
    Color color = Color::Red;
    Node* left = nullptr;
    Node* right = nullptr;
    Node* parent = nullptr;
};

struct RBTree {
    Node* nil = nullptr;
    Node* root = nullptr;

    /*
     * 功能：构造红黑树并初始化 nil 哨兵
     */
    RBTree() {
        nil = new Node();
        nil->color = Color::Black;
        nil->left = nil->right = nil->parent = nil;
        root = nil;
    }

    /*
     * 功能：析构并释放所有结点（不释放 nil 的子指针，因为均指向 nil）
     */
    ~RBTree() {
        destroy(root);
        delete nil;
    }

    /*
     * 功能：递归释放以 x 为根的子树（遇到 nil 停止）
     */
    void destroy(Node* x) {
        if (x == nil) return;
        destroy(x->left);
        destroy(x->right);
        delete x;
    }

    /*
     * 功能：查找 key 并统计比较次数 comparisons
     * 返回值：命中返回结点指针；未命中返回 nil
     */
    Node* find(long long x, int& comparisons) const {
        comparisons = 0;
        Node* cur = root;
        while (cur != nil) {
            ++comparisons;
            if (x == cur->key) return cur;
            if (x < cur->key) cur = cur->left;
            else cur = cur->right;
        }
        return nil;
    }

    /*
     * 功能：左旋（围绕 x）
     */
    void left_rotate(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        if (y->left != nil) y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == nil) root = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
    }

    /*
     * 功能：右旋（围绕 y）
     */
    void right_rotate(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        if (x->right != nil) x->right->parent = y;
        x->parent = y->parent;
        if (y->parent == nil) root = x;
        else if (y == y->parent->left) y->parent->left = x;
        else y->parent->right = x;
        x->right = y;
        y->parent = x;
    }

    /*
     * 功能：插入 key（不允许重复），并做插入修复保持红黑性质
     */
    bool insert(long long key) {
        Node* y = nil;
        Node* x = root;
        while (x != nil) {
            y = x;
            if (key == x->key) return false;
            if (key < x->key) x = x->left;
            else x = x->right;
        }

        Node* z = new Node();
        z->key = key;
        z->color = Color::Red;
        z->left = z->right = nil;
        z->parent = y;
        if (y == nil) root = z;
        else if (key < y->key) y->left = z;
        else y->right = z;

        insert_fixup(z);
        return true;
    }

    /*
     * 功能：插入修复（教材标准算法）
     */
    void insert_fixup(Node* z) {
        while (z->parent->color == Color::Red) {
            if (z->parent == z->parent->parent->left) {
                Node* y = z->parent->parent->right;
                if (y->color == Color::Red) {
                    z->parent->color = Color::Black;
                    y->color = Color::Black;
                    z->parent->parent->color = Color::Red;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->right) {
                        z = z->parent;
                        left_rotate(z);
                    }
                    z->parent->color = Color::Black;
                    z->parent->parent->color = Color::Red;
                    right_rotate(z->parent->parent);
                }
            } else {
                Node* y = z->parent->parent->left;
                if (y->color == Color::Red) {
                    z->parent->color = Color::Black;
                    y->color = Color::Black;
                    z->parent->parent->color = Color::Red;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        right_rotate(z);
                    }
                    z->parent->color = Color::Black;
                    z->parent->parent->color = Color::Red;
                    left_rotate(z->parent->parent);
                }
            }
        }
        root->color = Color::Black;
    }

    /*
     * 功能：中序遍历输出（升序序列）
     */
    void inorder(Node* x, std::vector<long long>& out) const {
        if (x == nil) return;
        inorder(x->left, out);
        out.push_back(x->key);
        inorder(x->right, out);
    }

    /*
     * 功能：计算黑高（沿最左路径统计黑结点数）
     */
    int black_height() const {
        int bh = 0;
        Node* x = root;
        while (x != nil) {
            if (x->color == Color::Black) ++bh;
            x = x->left;
        }
        return bh;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q = 0;
    if (!(std::cin >> q)) return 0;

    RBTree t;
    for (int i = 0; i < q; ++i) {
        std::string op;
        std::cin >> op;
        if (op == "insert") {
            long long x = 0;
            std::cin >> x;
            std::cout << (t.insert(x) ? "YES\n" : "NO\n");
        } else if (op == "find") {
            long long x = 0;
            std::cin >> x;
            int cmp = 0;
            Node* hit = t.find(x, cmp);
            std::cout << ((hit != t.nil) ? "YES " : "NO ") << cmp << "\n";
        } else if (op == "inorder") {
            std::vector<long long> seq;
            t.inorder(t.root, seq);
            if (seq.empty()) {
                std::cout << "EMPTY\n";
                continue;
            }
            for (size_t j = 0; j < seq.size(); ++j) {
                if (j) std::cout << ' ';
                std::cout << seq[j];
            }
            std::cout << "\n";
        } else if (op == "black_height") {
            std::cout << t.black_height() << "\n";
        } else {
            std::cout << "ERROR\n";
        }
    }
    return 0;
}
