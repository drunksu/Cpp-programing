/*
 * 文件名：binary_search_tree_dynamic.cpp
 * 功能：二叉搜索树（BST）的动态插入/删除/查找，并计算成功与不成功 ASL
 *
 * BST 性质：
 *   左子树键值 < 根键值 < 右子树键值（本文件假设 key 互不相同，重复插入拒绝）
 *
 * 输入格式：
 *   q
 *   接下来 q 行操作：
 *     insert x    插入（YES/NO）
 *     erase x     删除（YES/NO）
 *     find x      查找（YES/NO comparisons），comparisons 为与结点 key 比较次数
 *     inorder     输出中序序列（升序；空树输出 EMPTY）
 *     asl         输出成功/不成功 ASL（以“比较次数”为代价）
 *
 * ASL 计算说明（根深度记为 0）：
 *   - 内部路径长度 IPL = Σ depth(内部结点)
 *   - 成功 ASL = (IPL + n) / n
 *   - 外部路径长度 EPL（空链）满足：EPL = IPL + 2n
 *   - 不成功 ASL = EPL / (n + 1)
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
};

static void destroy(Node* root) {
    if (!root) return;
    destroy(root->left);
    destroy(root->right);
    delete root;
}

/*
 * 功能：查找 x，并统计比较次数 comparisons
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
 * 功能：插入 x（不允许重复）
 */
static bool insert(Node*& root, long long x) {
    if (!root) {
        root = new Node();
        root->key = x;
        return true;
    }
    Node* cur = root;
    while (true) {
        if (x == cur->key) return false;
        if (x < cur->key) {
            if (!cur->left) {
                cur->left = new Node();
                cur->left->key = x;
                return true;
            }
            cur = cur->left;
        } else {
            if (!cur->right) {
                cur->right = new Node();
                cur->right->key = x;
                return true;
            }
            cur = cur->right;
        }
    }
}

/*
 * 功能：找到以 root 为根子树的最小结点（中序后继的常用工具）
 */
static Node* find_min(Node* root) {
    Node* cur = root;
    while (cur && cur->left) cur = cur->left;
    return cur;
}

/*
 * 功能：删除 x（若结点有两个孩子，用后继覆盖再递归删除后继）
 */
static bool erase(Node*& root, long long x) {
    if (!root) return false;
    if (x < root->key) return erase(root->left, x);
    if (x > root->key) return erase(root->right, x);

    if (!root->left && !root->right) {
        delete root;
        root = nullptr;
        return true;
    }
    if (!root->left) {
        Node* t = root;
        root = root->right;
        delete t;
        return true;
    }
    if (!root->right) {
        Node* t = root;
        root = root->left;
        delete t;
        return true;
    }
    Node* succ = find_min(root->right);
    root->key = succ->key;
    return erase(root->right, succ->key);
}

/*
 * 功能：中序遍历输出（得到升序序列）
 */
static void inorder(Node* root, std::vector<long long>& out) {
    if (!root) return;
    inorder(root->left, out);
    out.push_back(root->key);
    inorder(root->right, out);
}

/*
 * 功能：统计内部路径长度 IPL（depth 从 0 开始）
 */
static void compute_internal_path_length(Node* root, int depth, long long& sum_depths, int& node_count) {
    if (!root) return;
    ++node_count;
    sum_depths += depth;
    compute_internal_path_length(root->left, depth + 1, sum_depths, node_count);
    compute_internal_path_length(root->right, depth + 1, sum_depths, node_count);
}

/*
 * 功能：输出成功/不成功 ASL
 */
static void print_asl(Node* root) {
    long long ipl = 0;
    int n = 0;
    compute_internal_path_length(root, 0, ipl, n);
    if (n == 0) {
        std::cout << "0 0\n";
        return;
    }
    double asl_success = (static_cast<double>(ipl) + static_cast<double>(n)) / static_cast<double>(n);
    long long epl = ipl + 2LL * static_cast<long long>(n);
    double asl_unsuccess = static_cast<double>(epl) / static_cast<double>(n + 1);
    std::cout << asl_success << " " << asl_unsuccess << "\n";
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
            bool ok = contains(root, x, cmp);
            std::cout << (ok ? "YES " : "NO ") << cmp << "\n";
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
        } else if (op == "asl") {
            print_asl(root);
        } else {
            std::cout << "ERROR\n";
        }
    }

    destroy(root);
    return 0;
}
