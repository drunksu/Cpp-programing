/*
 * 文件名：linked_stack.cpp
 * 功能：链栈（链式存储实现栈）的完整实现与典型操作演示
 *
 * 输入格式：
 *   q
 *   接下来 q 行，每行一个操作：
 *     push x      （入栈）
 *     pop         （出栈并输出被弹出的元素）
 *     top         （输出栈顶元素）
 *     size        （输出栈中元素个数）
 *     empty       （输出 YES/NO）
 *
 * 输出格式：
 *   pop/top/size/empty 按要求输出；
 *   若 pop/top 在空栈上执行输出 ERROR。
 */

#include <iostream>
#include <string>

class LinkedStack {
private:
    struct Node {
        int value = 0;
        Node* next = nullptr;
    };

public:
    /*
     * 功能：构造空链栈
     * 参数：无
     * 返回值：无
     */
    LinkedStack() : top_(nullptr), size_(0) {}

    /*
     * 功能：析构，释放全部结点
     * 参数：无
     * 返回值：无
     */
    ~LinkedStack() { clear(); }

    /*
     * 功能：判断是否为空栈
     * 参数：无
     * 返回值：空栈返回 true，否则返回 false
     */
    bool empty() const { return top_ == nullptr; }

    /*
     * 功能：获取栈大小
     * 参数：无
     * 返回值：元素个数
     */
    int size() const { return size_; }

    /*
     * 功能：入栈
     * 参数：
     *   x：待入栈元素
     * 返回值：无（链栈一般不需要判满）
     */
    void push(int x) {
        Node* node = new Node();
        node->value = x;
        node->next = top_;
        top_ = node;
        ++size_;
    }

    /*
     * 功能：取栈顶元素
     * 参数：
     *   out_value：输出参数，返回栈顶元素值
     * 返回值：成功返回 true；空栈返回 false
     */
    bool top(int& out_value) const {
        if (empty()) return false;
        out_value = top_->value;
        return true;
    }

    /*
     * 功能：出栈
     * 参数：
     *   out_value：输出参数，返回弹出元素
     * 返回值：成功返回 true；空栈返回 false
     */
    bool pop(int& out_value) {
        if (empty()) return false;
        Node* node = top_;
        out_value = node->value;
        top_ = node->next;
        delete node;
        --size_;
        return true;
    }

private:
    /*
     * 功能：清空栈
     * 参数：无
     * 返回值：无
     */
    void clear() {
        Node* cur = top_;
        while (cur != nullptr) {
            Node* next = cur->next;
            delete cur;
            cur = next;
        }
        top_ = nullptr;
        size_ = 0;
    }

    Node* top_;
    int size_;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q = 0;
    if (!(std::cin >> q)) return 0;

    LinkedStack st;
    for (int i = 0; i < q; ++i) {
        std::string op;
        std::cin >> op;

        if (op == "push") {
            int x = 0;
            std::cin >> x;
            st.push(x);
        } else if (op == "pop") {
            int v = 0;
            if (!st.pop(v)) {
                std::cout << "ERROR\n";
            } else {
                std::cout << v << "\n";
            }
        } else if (op == "top") {
            int v = 0;
            if (!st.top(v)) {
                std::cout << "ERROR\n";
            } else {
                std::cout << v << "\n";
            }
        } else if (op == "size") {
            std::cout << st.size() << "\n";
        } else if (op == "empty") {
            std::cout << (st.empty() ? "YES\n" : "NO\n");
        } else {
            std::cout << "ERROR\n";
        }
    }

    return 0;
}

