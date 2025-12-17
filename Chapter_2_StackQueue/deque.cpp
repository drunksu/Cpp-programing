/*
 * 文件名：deque.cpp
 * 功能：双端队列 Deque（两端均可插入/删除）的顺序实现（循环数组）
 *
 * 输入格式：
 *   max_size
 *   q
 *   接下来 q 行，每行一个操作：
 *     push_front x
 *     push_back x
 *     pop_front         （弹出并输出队头）
 *     pop_back          （弹出并输出队尾）
 *     front             （输出队头元素）
 *     back              （输出队尾元素）
 *     size              （输出元素个数）
 *     empty             （输出 YES/NO）
 *     full              （输出 YES/NO）
 *
 * 输出格式：
 *   pop/front/back/size/empty/full 按要求输出；
 *   在空结构上执行 pop/front/back 输出 ERROR；
 *   在满结构上执行 push 输出 ERROR。
 */

#include <iostream>
#include <string>
#include <vector>

class Deque {
public:
    /*
     * 功能：构造双端队列
     * 参数：
     *   max_size：容量
     * 返回值：无
     */
    explicit Deque(int max_size) : data_(max_size), max_size_(max_size) {}

    /*
     * 功能：判空
     * 参数：无
     * 返回值：空返回 true，否则返回 false
     */
    bool empty() const { return size_ == 0; }

    /*
     * 功能：判满
     * 参数：无
     * 返回值：满返回 true，否则返回 false
     */
    bool full() const { return size_ == max_size_; }

    /*
     * 功能：获取元素个数
     * 参数：无
     * 返回值：元素数量
     */
    int size() const { return size_; }

    /*
     * 功能：从队头插入
     * 参数：
     *   x：插入值
     * 返回值：成功返回 true；满返回 false
     */
    bool push_front(int x) {
        if (full()) return false;
        head_ = (head_ - 1 + max_size_) % max_size_;
        data_[head_] = x;
        ++size_;
        return true;
    }

    /*
     * 功能：从队尾插入
     * 参数：
     *   x：插入值
     * 返回值：成功返回 true；满返回 false
     */
    bool push_back(int x) {
        if (full()) return false;
        data_[tail_] = x;
        tail_ = (tail_ + 1) % max_size_;
        ++size_;
        return true;
    }

    /*
     * 功能：取队头
     * 参数：
     *   out_value：输出参数
     * 返回值：成功返回 true；空返回 false
     */
    bool front(int& out_value) const {
        if (empty()) return false;
        out_value = data_[head_];
        return true;
    }

    /*
     * 功能：取队尾
     * 参数：
     *   out_value：输出参数
     * 返回值：成功返回 true；空返回 false
     */
    bool back(int& out_value) const {
        if (empty()) return false;
        int last = (tail_ - 1 + max_size_) % max_size_;
        out_value = data_[last];
        return true;
    }

    /*
     * 功能：从队头弹出
     * 参数：
     *   out_value：输出参数，返回弹出的值
     * 返回值：成功返回 true；空返回 false
     */
    bool pop_front(int& out_value) {
        if (empty()) return false;
        out_value = data_[head_];
        head_ = (head_ + 1) % max_size_;
        --size_;
        return true;
    }

    /*
     * 功能：从队尾弹出
     * 参数：
     *   out_value：输出参数，返回弹出的值
     * 返回值：成功返回 true；空返回 false
     */
    bool pop_back(int& out_value) {
        if (empty()) return false;
        tail_ = (tail_ - 1 + max_size_) % max_size_;
        out_value = data_[tail_];
        --size_;
        return true;
    }

private:
    std::vector<int> data_;
    int max_size_ = 0;
    int head_ = 0;
    int tail_ = 0;
    int size_ = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int max_size = 0;
    if (!(std::cin >> max_size)) return 0;
    if (max_size <= 0) return 0;
    int q = 0;
    std::cin >> q;

    Deque dq(max_size);
    for (int i = 0; i < q; ++i) {
        std::string op;
        std::cin >> op;

        if (op == "push_front") {
            int x = 0;
            std::cin >> x;
            if (!dq.push_front(x)) std::cout << "ERROR\n";
        } else if (op == "push_back") {
            int x = 0;
            std::cin >> x;
            if (!dq.push_back(x)) std::cout << "ERROR\n";
        } else if (op == "pop_front") {
            int v = 0;
            if (!dq.pop_front(v)) std::cout << "ERROR\n";
            else std::cout << v << "\n";
        } else if (op == "pop_back") {
            int v = 0;
            if (!dq.pop_back(v)) std::cout << "ERROR\n";
            else std::cout << v << "\n";
        } else if (op == "front") {
            int v = 0;
            if (!dq.front(v)) std::cout << "ERROR\n";
            else std::cout << v << "\n";
        } else if (op == "back") {
            int v = 0;
            if (!dq.back(v)) std::cout << "ERROR\n";
            else std::cout << v << "\n";
        } else if (op == "size") {
            std::cout << dq.size() << "\n";
        } else if (op == "empty") {
            std::cout << (dq.empty() ? "YES\n" : "NO\n");
        } else if (op == "full") {
            std::cout << (dq.full() ? "YES\n" : "NO\n");
        } else {
            std::cout << "ERROR\n";
        }
    }
    return 0;
}
