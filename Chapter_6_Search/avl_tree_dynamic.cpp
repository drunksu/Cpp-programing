/*
 * 文件名：avl_tree_dynamic.cpp
 * 功能：AVL 平衡二叉搜索树（动态插入/删除/查找）
 *
 * AVL 约束：
 *   任意结点的平衡因子 BF = height(left) - height(right)，满足 |BF| <= 1
 *   当插入/删除破坏平衡时，通过旋转（LL/RR/LR/RL）局部调整恢复平衡
 *
 * 输入格式：
 *   q
 *   接下来 q 行操作：
 *     insert x    插入（YES/NO）
 *     erase x     删除（YES/NO）
 *     find x      查找（YES/NO comparisons）
 *     inorder     输出中序序列（升序；空树输出 EMPTY）
 *     height      输出整棵树高度
 *
 * 输出格式：
 *   按操作要求输出。
 */

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Node {
    long long key = 0;
    int height = 1;
    Node* left = nullptr;
    Node* right = nullptr;
};

static int height(Node* n) { return n ? n->height : 0; }

/*
 * 功能：更新结点高度（由孩子高度推出）
 */
static void pull(Node* n) {
    if (!n) return;
    n->height = 1 + std::max(height(n->left), height(n->right));
}

/*
 * 功能：计算平衡因子 BF
 */
static int balance_factor(Node* n) { return n ? height(n->left) - height(n->right) : 0; }

/*
 * 功能：右旋（用于 LL 或 LR 的第二步）
 */
static Node* rotate_right(Node* y) {
    Node* x = y->left;
    Node* t2 = x->right;
    x->right = y;
    y->left = t2;
    pull(y);
    pull(x);
    return x;
}

/*
 * 功能：左旋（用于 RR 或 RL 的第二步）
 */
static Node* rotate_left(Node* x) {
    Node* y = x->right;
    Node* t2 = y->left;
    y->left = x;
    x->right = t2;
    pull(x);
    pull(y);
    return y;
}

/*
 * 功能：对结点进行平衡化（必要时执行单旋或双旋）
 */
static Node* rebalance(Node* n) {
    if (!n) return n;
    pull(n);
    int bf = balance_factor(n);
    if (bf > 1) {
        if (balance_factor(n->left) < 0) n->left = rotate_left(n->left);
        return rotate_right(n);
    }
    if (bf < -1) {
        if (balance_factor(n->right) > 0) n->right = rotate_right(n->right);
        return rotate_left(n);
    }
    return n;
}

/*
 * 功能：插入（递归插入后回溯平衡）
 * 返回值：新的子树根；inserted 标记是否插入成功（不允许重复）
 */
static Node* insert(Node* root, long long x, bool& inserted) {
    if (!root) {
        inserted = true;
        Node* n = new Node();
        n->key = x;
        return n;
    }
    if (x == root->key) {
        inserted = false;
        return root;
    }
    if (x < root->key) root->left = insert(root->left, x, inserted);
    else root->right = insert(root->right, x, inserted);
    return rebalance(root);
}

/*
 * 功能：找到以 root 为根子树的最小结点
 */
static Node* find_min(Node* root) {
    Node* cur = root;
    while (cur && cur->left) cur = cur->left;
    return cur;
}

/*
 * 功能：删除（递归删除后回溯平衡）
 * 返回值：新的子树根；erased 标记是否删除成功
 */
static Node* erase(Node* root, long long x, bool& erased) {
    if (!root) {
        erased = false;
        return nullptr;
    }
    if (x < root->key) {
        root->left = erase(root->left, x, erased);
        return rebalance(root);
    }
    if (x > root->key) {
        root->right = erase(root->right, x, erased);
        return rebalance(root);
    }

    erased = true;
    if (!root->left && !root->right) {
        delete root;
        return nullptr;
    }
    if (!root->left) {
        Node* r = root->right;
        delete root;
        return r;
    }
    if (!root->right) {
        Node* l = root->left;
        delete root;
        return l;
    }
    Node* succ = find_min(root->right);
    root->key = succ->key;
    bool dummy = false;
    root->right = erase(root->right, succ->key, dummy);
    return rebalance(root);
}

/*
 * 功能：查找并统计比较次数 comparisons
 */
static bool contains(Node* root, long long x, int& comparisons) {
    comparisons = 0;
    Node* cur = root;
    while (cur) {
        ++comparisons;
        if (x == cur->key) return true;
        if (x < cur->key) cur = cur->left;
        else cur = cur->right;
    }
    return false;
}

/*
 * 功能：中序输出（升序序列）
 */
static void inorder(Node* root, std::vector<long long>& out) {
    if (!root) return;
    inorder(root->left, out);
    out.push_back(root->key);
    inorder(root->right, out);
}

/*
 * 功能：释放整棵树
 */
static void destroy(Node* root) {
    if (!root) return;
    destroy(root->left);
    destroy(root->right);
    delete root;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q = 0;
    if (!(std::cin >> q)) return 0;

    Node* root = nullptr;
    for (int i = 0; i < q; ++i) {
        std::string op;
        std::cin >> op;
        if (op == "insert") {
            long long x = 0;
            std::cin >> x;
            bool inserted = false;
            root = insert(root, x, inserted);
            std::cout << (inserted ? "YES\n" : "NO\n");
        } else if (op == "erase") {
            long long x = 0;
            std::cin >> x;
            bool erased = false;
            root = erase(root, x, erased);
            std::cout << (erased ? "YES\n" : "NO\n");
        } else if (op == "find") {
            long long x = 0;
            std::cin >> x;
            int cmp = 0;
            bool ok = contains(root, x, cmp);
            std::cout << (ok ? "YES " : "NO ") << cmp << "\n";
        } else if (op == "height") {
            std::cout << height(root) << "\n";
        } else if (op == "inorder") {
            std::vector<long long> seq;
            inorder(root, seq);
            if (seq.empty()) {
                std::cout << "EMPTY\n";
                continue;
            }
            for (size_t j = 0; j < seq.size(); ++j) {
                if (j) std::cout << ' ';
                std::cout << seq[j];
            }
            std::cout << "\n";
        } else {
            std::cout << "ERROR\n";
        }
    }

    destroy(root);
    return 0;
}
