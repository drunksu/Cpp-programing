/*
 * 文件名：threaded_binary_tree.cpp
 * 功能：中序线索二叉树的建立、线索遍历、前驱/后继查找
 *
 * 线索二叉树思想：
 *   - 对二叉树进行中序遍历时，每个结点都有一个中序前驱与中序后继（除首尾外）
 *   - 对于空左/右孩子指针，可用来存放指向前驱/后继的线索
 *
 * 本文件实现：
 *   - 先用“先序 + #”构造普通二叉树
 *   - 将其线索化为“中序线索二叉树”
 *   - 支持：
 *       inorder_threaded    输出线索遍历的中序序列
 *       pred x              输出结点 x 的中序前驱；不存在输出 NONE
 *       succ x              输出结点 x 的中序后继；不存在输出 NONE
 *
 * 输入格式：
 *   一行：先序 token（空格分隔），token 为单字符，# 表示空
 *   q
 *   接下来 q 行操作：
 *     inorder_threaded
 *     pred x
 *     succ x
 *
 * 输出格式：
 *   对 inorder_threaded 输出一行（空树输出 EMPTY）
 *   对 pred/succ 输出一行：前驱/后继字符或 NONE；结点不存在输出 ERROR
 */

#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

struct TNode {
    char value = 0;
    TNode* left = nullptr;
    TNode* right = nullptr;
    bool ltag = false;
    bool rtag = false;
};

/*
 * 功能：构造普通二叉树（先序 + #）
 * 参数：
 *   tokens：token 列表
 *   idx：读取位置（引用）
 *   index：结点索引表（value -> 指针），便于按值查询
 * 返回值：子树根指针
 */
static TNode* build_tree(const std::vector<std::string>& tokens, int& idx,
                         std::unordered_map<char, TNode*>& index) {
    if (idx >= static_cast<int>(tokens.size())) return nullptr;
    const std::string& t = tokens[idx++];
    if (t == "#") return nullptr;

    TNode* node = new TNode();
    node->value = t[0];
    index[node->value] = node;
    node->left = build_tree(tokens, idx, index);
    node->right = build_tree(tokens, idx, index);
    return node;
}

/*
 * 功能：释放线索树结点（按真实孩子指针释放）
 * 参数：
 *   root：根
 * 返回值：无
 */
static void destroy(TNode* root) {
    if (!root) return;
    if (!root->ltag) destroy(root->left);
    if (!root->rtag) destroy(root->right);
    delete root;
}

/*
 * 功能：中序线索化（递归）
 * 参数：
 *   cur：当前结点
 *   prev：中序遍历中的前驱结点（引用）
 * 返回值：无
 */
static void inorder_threading(TNode* cur, TNode*& prev) {
    if (!cur) return;

    if (!cur->ltag) inorder_threading(cur->left, prev);

    if (cur->left == nullptr) {
        cur->ltag = true;
        cur->left = prev;
    }
    if (prev && prev->right == nullptr) {
        prev->rtag = true;
        prev->right = cur;
    }
    prev = cur;

    if (!cur->rtag) inorder_threading(cur->right, prev);
}

/*
 * 功能：线索化整棵树，并处理最后结点后继线索
 * 参数：
 *   root：根
 * 返回值：无
 */
static void build_inorder_threaded(TNode* root) {
    TNode* prev = nullptr;
    inorder_threading(root, prev);
    if (prev && prev->right == nullptr) {
        prev->rtag = true;
        prev->right = nullptr;
    }
}

/*
 * 功能：找到中序遍历下的第一个结点（从 root 出发）
 * 参数：
 *   root：根
 * 返回值：第一个结点指针
 */
static TNode* first_inorder(TNode* root) {
    if (!root) return nullptr;
    TNode* cur = root;
    while (cur && !cur->ltag && cur->left) {
        cur = cur->left;
    }
    return cur;
}

/*
 * 功能：获取中序后继
 * 参数：
 *   node：结点
 * 返回值：后继结点指针；不存在返回 nullptr
 */
static TNode* inorder_successor(TNode* node) {
    if (!node) return nullptr;
    if (node->rtag) return node->right;
    TNode* cur = node->right;
    while (cur && !cur->ltag && cur->left) {
        cur = cur->left;
    }
    return cur;
}

/*
 * 功能：获取中序前驱
 * 参数：
 *   node：结点
 * 返回值：前驱结点指针；不存在返回 nullptr
 */
static TNode* inorder_predecessor(TNode* node) {
    if (!node) return nullptr;
    if (node->ltag) return node->left;
    TNode* cur = node->left;
    while (cur && !cur->rtag && cur->right) {
        cur = cur->right;
    }
    return cur;
}

/*
 * 功能：输出线索中序遍历序列
 * 参数：
 *   root：根
 * 返回值：无
 */
static void print_threaded_inorder(TNode* root) {
    std::vector<char> seq;
    for (TNode* cur = first_inorder(root); cur != nullptr; cur = inorder_successor(cur)) {
        seq.push_back(cur->value);
    }
    if (seq.empty()) {
        std::cout << "EMPTY\n";
        return;
    }
    for (size_t i = 0; i < seq.size(); ++i) {
        if (i) std::cout << ' ';
        std::cout << seq[i];
    }
    std::cout << "\n";
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string line;
    std::getline(std::cin, line);
    if (!std::cin.good() && line.empty()) return 0;

    std::istringstream iss(line);
    std::vector<std::string> tokens;
    std::string t;
    while (iss >> t) tokens.push_back(t);

    int idx = 0;
    std::unordered_map<char, TNode*> index;
    TNode* root = build_tree(tokens, idx, index);

    build_inorder_threaded(root);

    int q = 0;
    std::cin >> q;
    for (int i = 0; i < q; ++i) {
        std::string op;
        std::cin >> op;
        if (op == "inorder_threaded") {
            print_threaded_inorder(root);
        } else if (op == "pred") {
            char x = 0;
            std::cin >> x;
            if (!index.count(x)) {
                std::cout << "ERROR\n";
                continue;
            }
            TNode* p = inorder_predecessor(index[x]);
            if (!p) std::cout << "NONE\n";
            else std::cout << p->value << "\n";
        } else if (op == "succ") {
            char x = 0;
            std::cin >> x;
            if (!index.count(x)) {
                std::cout << "ERROR\n";
                continue;
            }
            TNode* s = inorder_successor(index[x]);
            if (!s) std::cout << "NONE\n";
            else std::cout << s->value << "\n";
        } else {
            std::cout << "ERROR\n";
        }
    }

    destroy(root);
    return 0;
}

