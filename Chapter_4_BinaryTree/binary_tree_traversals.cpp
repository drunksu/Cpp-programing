/*
 * 文件名：binary_tree_traversals.cpp
 * 功能：二叉树的链式存储与遍历（递归/非递归/层次遍历）
 *
 * 二叉树构造输入（常见表示）：
 *   使用先序序列 + 空结点标记 # 来唯一确定一棵二叉树。
 *   例如：A B # # C # #  表示：
 *       A
 *      / \
 *     B   C
 *
 * 输入格式：
 *   一行：先序序列 token（用空格分隔），token 为单个字符，# 表示空
 * 输出格式：
 *   一行：先序遍历（递归）
 *   一行：中序遍历（递归）
 *   一行：后序遍历（递归）
 *   一行：先序遍历（非递归）
 *   一行：中序遍历（非递归）
 *   一行：后序遍历（非递归）
 *   一行：层次遍历（队列）
 *
 * 输出约定：
 *   若遍历序列为空输出 EMPTY；否则以空格分隔输出结点字符。
 */

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Node {
    char value = 0;
    Node* left = nullptr;
    Node* right = nullptr;
};

/*
 * 功能：从 token 序列按先序 + # 递归构造二叉树
 * 参数：
 *   tokens：token 数组
 *   idx：当前读取位置（引用）
 * 返回值：构造得到的子树根指针；若读到 # 返回 nullptr
 */
static Node* build_from_preorder_with_null(const std::vector<std::string>& tokens, int& idx) {
    if (idx >= static_cast<int>(tokens.size())) return nullptr;
    const std::string& t = tokens[idx++];
    if (t == "#") return nullptr;

    Node* node = new Node();
    node->value = t[0];
    node->left = build_from_preorder_with_null(tokens, idx);
    node->right = build_from_preorder_with_null(tokens, idx);
    return node;
}

/*
 * 功能：释放二叉树全部结点
 * 参数：
 *   root：根结点
 * 返回值：无
 */
static void destroy(Node* root) {
    if (!root) return;
    destroy(root->left);
    destroy(root->right);
    delete root;
}

/*
 * 功能：递归先序遍历
 * 参数：
 *   root：根结点
 *   out：输出序列（引用）
 * 返回值：无
 */
static void preorder_recursive(Node* root, std::vector<char>& out) {
    if (!root) return;
    out.push_back(root->value);
    preorder_recursive(root->left, out);
    preorder_recursive(root->right, out);
}

/*
 * 功能：递归中序遍历
 * 参数：
 *   root：根结点
 *   out：输出序列（引用）
 * 返回值：无
 */
static void inorder_recursive(Node* root, std::vector<char>& out) {
    if (!root) return;
    inorder_recursive(root->left, out);
    out.push_back(root->value);
    inorder_recursive(root->right, out);
}

/*
 * 功能：递归后序遍历
 * 参数：
 *   root：根结点
 *   out：输出序列（引用）
 * 返回值：无
 */
static void postorder_recursive(Node* root, std::vector<char>& out) {
    if (!root) return;
    postorder_recursive(root->left, out);
    postorder_recursive(root->right, out);
    out.push_back(root->value);
}

/*
 * 功能：非递归先序遍历（栈）
 * 参数：
 *   root：根结点
 * 返回值：遍历序列
 */
static std::vector<char> preorder_iterative(Node* root) {
    std::vector<char> res;
    std::vector<Node*> st;
    if (root) st.push_back(root);
    while (!st.empty()) {
        Node* cur = st.back();
        st.pop_back();
        res.push_back(cur->value);
        if (cur->right) st.push_back(cur->right);
        if (cur->left) st.push_back(cur->left);
    }
    return res;
}

/*
 * 功能：非递归中序遍历（栈）
 * 参数：
 *   root：根结点
 * 返回值：遍历序列
 */
static std::vector<char> inorder_iterative(Node* root) {
    std::vector<char> res;
    std::vector<Node*> st;
    Node* cur = root;
    while (cur || !st.empty()) {
        while (cur) {
            st.push_back(cur);
            cur = cur->left;
        }
        cur = st.back();
        st.pop_back();
        res.push_back(cur->value);
        cur = cur->right;
    }
    return res;
}

/*
 * 功能：非递归后序遍历（栈，使用“上一次访问结点”技巧）
 * 参数：
 *   root：根结点
 * 返回值：遍历序列
 */
static std::vector<char> postorder_iterative(Node* root) {
    std::vector<char> res;
    std::vector<Node*> st;
    Node* cur = root;
    Node* last_visited = nullptr;
    while (cur || !st.empty()) {
        while (cur) {
            st.push_back(cur);
            cur = cur->left;
        }
        Node* peek = st.back();
        if (peek->right && last_visited != peek->right) {
            cur = peek->right;
        } else {
            res.push_back(peek->value);
            last_visited = peek;
            st.pop_back();
        }
    }
    return res;
}

/*
 * 功能：层次遍历（队列）
 * 参数：
 *   root：根结点
 * 返回值：遍历序列
 */
static std::vector<char> level_order(Node* root) {
    std::vector<char> res;
    if (!root) return res;
    std::vector<Node*> q;
    size_t head = 0;
    q.push_back(root);
    while (head < q.size()) {
        Node* cur = q[head++];
        res.push_back(cur->value);
        if (cur->left) q.push_back(cur->left);
        if (cur->right) q.push_back(cur->right);
    }
    return res;
}

/*
 * 功能：输出字符序列
 * 参数：
 *   seq：字符序列
 * 返回值：无
 */
static void print_seq(const std::vector<char>& seq) {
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
    Node* root = build_from_preorder_with_null(tokens, idx);

    std::vector<char> pre_r, in_r, post_r;
    preorder_recursive(root, pre_r);
    inorder_recursive(root, in_r);
    postorder_recursive(root, post_r);

    print_seq(pre_r);
    print_seq(in_r);
    print_seq(post_r);
    print_seq(preorder_iterative(root));
    print_seq(inorder_iterative(root));
    print_seq(postorder_iterative(root));
    print_seq(level_order(root));

    destroy(root);
    return 0;
}

