/*
 * 文件名：build_tree_from_orders.cpp
 * 功能：根据遍历序列唯一确定二叉树（前序+中序 或 后序+中序），并输出各遍历序列
 *
 * 约定：
 *   - 结点值为单个大写字母或数字字符（不含空格）
 *   - 序列中元素互不重复（保证可唯一重建）
 *
 * 输入格式：
 *   mode               （pre_in 或 post_in）
 *   n
 *   seq1               （长度为 n 的字符串，如 ABD## 不在此文件使用 #）
 *   seq2               （长度为 n 的字符串）
 *
 * 对于 mode=pre_in：
 *   seq1 为前序序列，seq2 为中序序列
 * 对于 mode=post_in：
 *   seq1 为后序序列，seq2 为中序序列
 *
 * 输出格式：
 *   一行：前序序列
 *   一行：中序序列
 *   一行：后序序列
   一行：层次遍历序列
 *
 * 输出约定：
 *   用空格分隔字符；空树输出 EMPTY（本题 n>=1 默认非空）。
 */

#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

struct Node {
    char value = 0;
    Node* left = nullptr;
    Node* right = nullptr;
};

/*
 * 功能：释放二叉树
 * 参数：
 *   root：根
 * 返回值：无
 */
static void destroy(Node* root) {
    if (!root) return;
    destroy(root->left);
    destroy(root->right);
    delete root;
}

/*
 * 功能：递归构造（前序+中序）
 * 参数：
 *   pre：前序
 *   pre_l, pre_r：前序区间 [l,r)
 *   in：中序
 *   in_l, in_r：中序区间 [l,r)
 *   pos_in：中序下标映射
 * 返回值：子树根
 */
static Node* build_pre_in(const std::string& pre, int pre_l, int pre_r,
                          const std::string& in, int in_l, int in_r,
                          const std::unordered_map<char, int>& pos_in) {
    if (pre_l >= pre_r) return nullptr;
    char root_val = pre[pre_l];
    int k = pos_in.at(root_val);
    int left_size = k - in_l;

    Node* root = new Node();
    root->value = root_val;
    root->left = build_pre_in(pre, pre_l + 1, pre_l + 1 + left_size, in, in_l, k, pos_in);
    root->right = build_pre_in(pre, pre_l + 1 + left_size, pre_r, in, k + 1, in_r, pos_in);
    return root;
}

/*
 * 功能：递归构造（后序+中序）
 * 参数：
 *   post：后序
 *   post_l, post_r：后序区间 [l,r)
 *   in：中序
 *   in_l, in_r：中序区间 [l,r)
 *   pos_in：中序下标映射
 * 返回值：子树根
 */
static Node* build_post_in(const std::string& post, int post_l, int post_r,
                           const std::string& in, int in_l, int in_r,
                           const std::unordered_map<char, int>& pos_in) {
    if (post_l >= post_r) return nullptr;
    char root_val = post[post_r - 1];
    int k = pos_in.at(root_val);
    int left_size = k - in_l;

    Node* root = new Node();
    root->value = root_val;
    root->left = build_post_in(post, post_l, post_l + left_size, in, in_l, k, pos_in);
    root->right = build_post_in(post, post_l + left_size, post_r - 1, in, k + 1, in_r, pos_in);
    return root;
}

/*
 * 功能：递归遍历（前序）
 */
static void preorder(Node* root, std::vector<char>& out) {
    if (!root) return;
    out.push_back(root->value);
    preorder(root->left, out);
    preorder(root->right, out);
}

/*
 * 功能：递归遍历（中序）
 */
static void inorder(Node* root, std::vector<char>& out) {
    if (!root) return;
    inorder(root->left, out);
    out.push_back(root->value);
    inorder(root->right, out);
}

/*
 * 功能：递归遍历（后序）
 */
static void postorder(Node* root, std::vector<char>& out) {
    if (!root) return;
    postorder(root->left, out);
    postorder(root->right, out);
    out.push_back(root->value);
}

/*
 * 功能：层次遍历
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
 * 功能：输出序列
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

    std::string mode;
    if (!(std::cin >> mode)) return 0;
    int n = 0;
    std::cin >> n;
    std::string seq1, seq2;
    std::cin >> seq1 >> seq2;

    std::unordered_map<char, int> pos_in;
    for (int i = 0; i < n; ++i) pos_in[seq2[i]] = i;

    Node* root = nullptr;
    if (mode == "pre_in") {
        root = build_pre_in(seq1, 0, n, seq2, 0, n, pos_in);
    } else if (mode == "post_in") {
        root = build_post_in(seq1, 0, n, seq2, 0, n, pos_in);
    } else {
        return 0;
    }

    std::vector<char> pre, in, post;
    preorder(root, pre);
    inorder(root, in);
    postorder(root, post);

    print_seq(pre);
    print_seq(in);
    print_seq(post);
    print_seq(level_order(root));

    destroy(root);
    return 0;
}

