/*
 * 文件名：seq_stack.cpp
 * 功能：顺序栈（数组实现栈）的完整实现与典型操作演示
 *
 * 输入格式：
 *   max_size
 *   q
 *   接下来 q 行，每行一个操作：
 *     push x      （入栈）
 *     pop         （出栈并输出被弹出的元素）
 *     top         （输出栈顶元素）
 *     size        （输出栈中元素个数）
 *     empty       （输出 YES/NO）
 *     full        （输出 YES/NO）
 *
 * 输出格式：
 *   pop/top/size/empty/full 按要求输出；
 *   若 pop/top 在空栈上执行输出 ERROR。
 */

#include <iostream>
#include <string>
#include <vector>

class SeqStack {
public:
    /*
     * 功能：构造顺序栈
     * 参数：
     *   max_size：最大容量
     * 返回值：无
     */
    explicit SeqStack(int max_size) : data_(max_size), max_size_(max_size), top_(-1) {}

    /*
     * 功能：判断栈是否为空
     * 参数：无
     * 返回值：空栈返回 true，否则返回 false
     */
    bool empty() const { return top_ == -1; }

    /*
     * 功能：判断栈是否为满
     * 参数：无
     * 返回值：满栈返回 true，否则返回 false
     */
    bool full() const { return top_ + 1 == max_size_; }

    /*
     * 功能：获取栈内元素个数
     * 参数：无
     * 返回值：栈大小
     */
    int size() const { return top_ + 1; }

    /*
     * 功能：入栈
     * 参数：
     *   x：待入栈元素
     * 返回值：入栈成功返回 true；满栈返回 false
     */
    bool push(int x) {
        if (full()) return false;
        data_[++top_] = x;
        return true;
    }

    /*
     * 功能：取栈顶元素
     * 参数：
     *   out_value：输出参数，返回栈顶元素值
     * 返回值：成功返回 true；空栈返回 false
     */
    bool top(int& out_value) const {
        if (empty()) return false;
        out_value = data_[top_];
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
        out_value = data_[top_--];
        return true;
    }

private:
    std::vector<int> data_;
    int max_size_ = 0;
    int top_ = -1;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int max_size = 0;
    if (!(std::cin >> max_size)) return 0;
    if (max_size <= 0) return 0;
    int q = 0;
    std::cin >> q;

    SeqStack st(max_size);
    for (int i = 0; i < q; ++i) {
        std::string op;
        std::cin >> op;

        if (op == "push") {
            int x = 0;
            std::cin >> x;
            if (!st.push(x)) {
                std::cout << "ERROR\n";
            }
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
        } else if (op == "full") {
            std::cout << (st.full() ? "YES\n" : "NO\n");
        } else {
            std::cout << "ERROR\n";
        }
    }

    return 0;
}

