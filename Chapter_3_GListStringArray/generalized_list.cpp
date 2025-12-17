/*
 * 文件名：generalized_list.cpp
 * 功能：广义表（Generalized List）的链式存储、递归解析与基本操作（长度/深度/输出）
 *
 * 广义表定义（常见教材约定）：
 *   广义表元素可以是原子（ATOM）或子表（LIST）。
 *   形式示例：
 *     ()                 空表
 *     (a,b,c)            顶层包含 3 个原子
 *     (a,(b,c),d)        顶层包含 原子a、子表(b,c)、原子d
 *
 * 深度定义（常见考点）：
 *   - 原子深度为 0
 *   - 空表深度为 1
 *   - 非空表深度为 1 + max(各元素深度)
 *
 * 输入格式：
 *   一行字符串 s（不含空格），表示一个广义表
 *   q
 *   接下来 q 行操作：
 *     length    （输出顶层元素个数）
 *     depth     （输出广义表深度）
 *     print     （输出规范化表示）
 *
 * 输出格式：
 *   每个操作输出一行结果
 */

#include <iostream>
#include <string>
#include <vector>
#include <cctype>

class GList {
private:
    struct Node {
        bool is_atom = false;
        std::string atom;
        Node* sub = nullptr;
        Node* next = nullptr;
    };

public:
    /*
     * 功能：从字符串解析构造广义表
     * 参数：
     *   s：广义表字符串（不含空格）
     * 返回值：构造后的 GList
     */
    static GList parse(const std::string& s) {
        size_t pos = 0;
        GList g;
        g.root_ = parse_list(s, pos);
        return g;
    }

    GList() = default;

    GList(const GList&) = delete;
    GList& operator=(const GList&) = delete;

    /*
     * 功能：移动构造（转移所有权）
     * 参数：
     *   other：被移动对象
     * 返回值：无
     */
    GList(GList&& other) noexcept {
        root_ = other.root_;
        other.root_ = nullptr;
    }

    /*
     * 功能：移动赋值（转移所有权）
     * 参数：
     *   other：被移动对象
     * 返回值：当前对象引用
     */
    GList& operator=(GList&& other) noexcept {
        if (this == &other) return *this;
        destroy(root_);
        root_ = other.root_;
        other.root_ = nullptr;
        return *this;
    }

    /*
     * 功能：析构，释放全部结点
     * 参数：无
     * 返回值：无
     */
    ~GList() {
        destroy(root_);
        root_ = nullptr;
    }

    /*
     * 功能：求广义表顶层长度（顶层元素个数）
     * 参数：无
     * 返回值：顶层元素数
     */
    int length() const {
        return list_length(root_);
    }

    /*
     * 功能：求广义表深度
     * 参数：无
     * 返回值：深度（ATOM 为 0，空表为 1）
     */
    int depth() const {
        return node_depth(root_);
    }

    /*
     * 功能：输出规范化广义表表示
     * 参数：
     *   out：输出流
     * 返回值：无
     */
    void print(std::ostream& out) const {
        print_node(out, root_);
        out << "\n";
    }

private:
    /*
     * 功能：跳过空白字符（本题输入约定无空格，但为健壮性保留）
     * 参数：
     *   s：字符串
     *   pos：当前位置（引用）
     * 返回值：无
     */
    static void skip_spaces(const std::string& s, size_t& pos) {
        while (pos < s.size() && std::isspace(static_cast<unsigned char>(s[pos]))) {
            ++pos;
        }
    }

    /*
     * 功能：解析一个原子（连续字母/数字/下划线）
     * 参数：
     *   s：字符串
     *   pos：当前位置（引用）
     * 返回值：原子字符串
     */
    static std::string parse_atom_token(const std::string& s, size_t& pos) {
        size_t start = pos;
        while (pos < s.size()) {
            unsigned char ch = static_cast<unsigned char>(s[pos]);
            if (std::isalnum(ch) || s[pos] == '_') {
                ++pos;
            } else {
                break;
            }
        }
        return s.substr(start, pos - start);
    }

    /*
     * 功能：解析广义表（必须以 '(' 开始）
     * 参数：
     *   s：输入字符串
     *   pos：当前位置（引用）
     * 返回值：返回 LIST 结点，其 sub 指向顶层第一个元素（可能为 nullptr 表示空表）
     */
    static Node* parse_list(const std::string& s, size_t& pos) {
        skip_spaces(s, pos);
        if (pos >= s.size() || s[pos] != '(') {
            return nullptr;
        }
        ++pos;

        Node* list_node = new Node();
        list_node->is_atom = false;
        list_node->sub = nullptr;
        list_node->next = nullptr;

        skip_spaces(s, pos);
        if (pos < s.size() && s[pos] == ')') {
            ++pos;
            return list_node;
        }

        Node* head = nullptr;
        Node* tail = nullptr;

        while (pos < s.size()) {
            skip_spaces(s, pos);
            Node* elem = nullptr;

            if (pos < s.size() && s[pos] == '(') {
                elem = new Node();
                elem->is_atom = false;
                elem->sub = parse_list(s, pos);
                elem->next = nullptr;
            } else {
                std::string token = parse_atom_token(s, pos);
                elem = new Node();
                elem->is_atom = true;
                elem->atom = token;
                elem->sub = nullptr;
                elem->next = nullptr;
            }

            if (!head) {
                head = tail = elem;
            } else {
                tail->next = elem;
                tail = elem;
            }

            skip_spaces(s, pos);
            if (pos < s.size() && s[pos] == ',') {
                ++pos;
                continue;
            }
            if (pos < s.size() && s[pos] == ')') {
                ++pos;
                break;
            }
            break;
        }

        list_node->sub = head;
        return list_node;
    }

    /*
     * 功能：释放结点及其后续链与子表
     * 参数：
     *   node：待释放结点
     * 返回值：无
     */
    static void destroy(Node* node) {
        if (!node) return;
        if (!node->is_atom) {
            destroy(node->sub);
        }
        destroy(node->next);
        delete node;
    }

    /*
     * 功能：计算 LIST 结点的顶层长度
     * 参数：
     *   list_node：LIST 结点（可能为 nullptr）
     * 返回值：顶层元素个数
     */
    static int list_length(const Node* list_node) {
        if (!list_node) return 0;
        if (list_node->is_atom) return 0;
        int cnt = 0;
        const Node* cur = list_node->sub;
        while (cur) {
            ++cnt;
            cur = cur->next;
        }
        return cnt;
    }

    /*
     * 功能：计算任意结点深度
     * 参数：
     *   node：结点
     * 返回值：深度（ATOM 为 0；空表为 1）
     */
    static int node_depth(const Node* node) {
        if (!node) return 1;
        if (node->is_atom) return 0;

        int max_child = 0;
        const Node* cur = node->sub;
        while (cur) {
            int d = 0;
            if (cur->is_atom) {
                d = 0;
            } else {
                d = node_depth(cur->sub);
            }
            if (d > max_child) max_child = d;
            cur = cur->next;
        }
        return 1 + max_child;
    }

    /*
     * 功能：输出广义表结点
     * 参数：
     *   out：输出流
     *   node：结点
     * 返回值：无
     */
    static void print_node(std::ostream& out, const Node* node) {
        if (!node) {
            out << "()";
            return;
        }
        if (node->is_atom) {
            out << node->atom;
            return;
        }
        out << '(';
        const Node* cur = node->sub;
        bool first = true;
        while (cur) {
            if (!first) out << ',';
            first = false;
            if (cur->is_atom) {
                out << cur->atom;
            } else {
                print_node(out, cur->sub);
            }
            cur = cur->next;
        }
        out << ')';
    }

    Node* root_ = nullptr;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    if (!(std::cin >> s)) return 0;
    GList g = GList::parse(s);

    int q = 0;
    std::cin >> q;
    for (int i = 0; i < q; ++i) {
        std::string op;
        std::cin >> op;
        if (op == "length") {
            std::cout << g.length() << "\n";
        } else if (op == "depth") {
            std::cout << g.depth() << "\n";
        } else if (op == "print") {
            g.print(std::cout);
        } else {
            std::cout << "ERROR\n";
        }
    }
    return 0;
}

