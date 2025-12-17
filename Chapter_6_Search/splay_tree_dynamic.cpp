/*
 * 文件名：splay_tree_dynamic.cpp
 * 功能：伸展树（Splay Tree）的动态插入/删除/查找
 *
 * 伸展树思想：
 *   - 每次访问（成功或失败）后，把“最近访问的结点”通过旋转伸展到根
 *   - 旋转模式：Zig、Zig-Zig、Zig-Zag
 *   - 均摊复杂度接近 O(log n)，对局部性访问具有优势
 *
 * 输入格式：
 *   q
 *   接下来 q 行操作：
 *     insert x    插入（YES/NO）
 *     erase x     删除（YES/NO）
 *     find x      查找（YES/NO comparisons），comparisons 为比较次数
 *     root        输出当前根 key（空树输出 EMPTY）
 *     inorder     输出中序序列（升序；空树输出 EMPTY）
 *
 * 输出格式：
 *   按操作要求输出。
 */

#include <iostream>
#include <string>
#include <vector>

struct Node {
    long long key = 0;
    Node* left = nullptr;
    Node* right = nullptr;
    Node* parent = nullptr;
};

static void destroy(Node* root) {
    if (!root) return;
    destroy(root->left);
    destroy(root->right);
    delete root;
}

/*
 * 功能：左旋（围绕 x）
 */
static void rotate_left(Node*& root, Node* x) {
    Node* y = x->right;
    if (!y) return;
    x->right = y->left;
    if (y->left) y->left->parent = x;
    y->parent = x->parent;
    if (!x->parent) root = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;
    y->left = x;
    x->parent = y;
}

/*
 * 功能：右旋（围绕 x）
 */
static void rotate_right(Node*& root, Node* x) {
    Node* y = x->left;
    if (!y) return;
    x->left = y->right;
    if (y->right) y->right->parent = x;
    y->parent = x->parent;
    if (!x->parent) root = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;
    y->right = x;
    x->parent = y;
}

/*
 * 功能：将结点 x 伸展到根（通过 Zig / Zig-Zig / Zig-Zag）
 */
static void splay(Node*& root, Node* x) {
    while (x && x->parent) {
        Node* p = x->parent;
        Node* g = p->parent;
        if (!g) {
            if (x == p->left) rotate_right(root, p);
            else rotate_left(root, p);
        } else if (x == p->left && p == g->left) {
            rotate_right(root, g);
            rotate_right(root, p);
        } else if (x == p->right && p == g->right) {
            rotate_left(root, g);
            rotate_left(root, p);
        } else if (x == p->right && p == g->left) {
            rotate_left(root, p);
            rotate_right(root, g);
        } else {
            rotate_right(root, p);
            rotate_left(root, g);
        }
    }
}

/*
 * 功能：查找 x；若命中则伸展该结点，否则伸展“最后访问结点”
 * 返回值：命中返回结点指针；未命中返回 nullptr
 */
static Node* find(Node*& root, long long x, int& comparisons) {
    comparisons = 0;
    Node* cur = root;
    Node* last = nullptr;
    while (cur) {
        last = cur;
        ++comparisons;
        if (x == cur->key) {
            splay(root, cur);
            return cur;
        }
        if (x < cur->key) cur = cur->left;
        else cur = cur->right;
    }
    if (last) splay(root, last);
    return nullptr;
}

/*
 * 功能：插入 x（不允许重复）
 * 做法：先 find 伸展到根，然后把新结点拼接成新根（保持 BST 性质）
 */
static bool insert(Node*& root, long long x) {
    if (!root) {
        root = new Node();
        root->key = x;
        return true;
    }
    int cmp = 0;
    Node* hit = find(root, x, cmp);
    if (hit) return false;

    Node* n = new Node();
    n->key = x;
    if (x < root->key) {
        n->right = root;
        n->left = root->left;
        if (n->left) n->left->parent = n;
        root->left = nullptr;
        root->parent = n;
        root = n;
    } else {
        n->left = root;
        n->right = root->right;
        if (n->right) n->right->parent = n;
        root->right = nullptr;
        root->parent = n;
        root = n;
    }
    return true;
}

/*
 * 功能：删除 x
 * 做法：先把 x 伸展到根，然后将左右子树拼接（左子树最大结点伸展为根）
 */
static bool erase(Node*& root, long long x) {
    if (!root) return false;
    int cmp = 0;
    Node* hit = find(root, x, cmp);
    if (!hit || hit->key != x) return false;

    Node* left = root->left;
    Node* right = root->right;
    if (left) left->parent = nullptr;
    if (right) right->parent = nullptr;
    delete root;
    root = nullptr;

    if (!left) {
        root = right;
        return true;
    }
    root = left;
    Node* cur = root;
    while (cur->right) cur = cur->right;
    splay(root, cur);
    root->right = right;
    if (right) right->parent = root;
    return true;
}

/*
 * 功能：中序遍历输出（升序序列）
 */
static void inorder(Node* root, std::vector<long long>& out) {
    if (!root) return;
    inorder(root->left, out);
    out.push_back(root->key);
    inorder(root->right, out);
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
            std::cout << (insert(root, x) ? "YES\n" : "NO\n");
        } else if (op == "erase") {
            long long x = 0;
            std::cin >> x;
            std::cout << (erase(root, x) ? "YES\n" : "NO\n");
        } else if (op == "find") {
            long long x = 0;
            std::cin >> x;
            int cmp = 0;
            Node* hit = find(root, x, cmp);
            std::cout << ((hit && hit->key == x) ? "YES " : "NO ") << cmp << "\n";
        } else if (op == "root") {
            if (!root) std::cout << "EMPTY\n";
            else std::cout << root->key << "\n";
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
