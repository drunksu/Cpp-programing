/*
 * 文件名：circular_queue.cpp
 * 功能：循环队列（顺序存储队列，解决“假溢出”）的实现与典型操作演示
 *
 * 输入格式：
 *   max_size
 *   q
 *   接下来 q 行，每行一个操作：
 *     enqueue x   （入队）
 *     dequeue     （出队并输出被弹出的元素）
 *     front       （输出队头元素）
 *     size        （输出队列元素个数）
 *     empty       （输出 YES/NO）
 *     full        （输出 YES/NO）
 *
 * 输出格式：
 *   dequeue/front/size/empty/full 按要求输出；
 *   若 dequeue/front 在空队列上执行输出 ERROR；
 *   若 enqueue 在满队列上执行输出 ERROR。
 */

#include <iostream>
#include <string>
#include <vector>

class CircularQueue {
public:
    /*
     * 功能：构造循环队列
     * 参数：
     *   max_size：队列容量
     * 返回值：无
     */
    explicit CircularQueue(int max_size) : data_(max_size), max_size_(max_size) {}

    /*
     * 功能：判断队列是否为空
     * 参数：无
     * 返回值：空队列返回 true，否则返回 false
     */
    bool empty() const { return size_ == 0; }

    /*
     * 功能：判断队列是否为满
     * 参数：无
     * 返回值：满队列返回 true，否则返回 false
     */
    bool full() const { return size_ == max_size_; }

    /*
     * 功能：获取队列长度
     * 参数：无
     * 返回值：元素个数
     */
    int size() const { return size_; }

    /*
     * 功能：入队
     * 参数：
     *   x：入队元素
     * 返回值：成功返回 true；满队列返回 false
     */
    bool enqueue(int x) {
        if (full()) return false;
        data_[tail_] = x;
        tail_ = (tail_ + 1) % max_size_;
        ++size_;
        return true;
    }

    /*
     * 功能：取队头元素
     * 参数：
     *   out_value：输出参数，返回队头元素
     * 返回值：成功返回 true；空队列返回 false
     */
    bool front(int& out_value) const {
        if (empty()) return false;
        out_value = data_[head_];
        return true;
    }

    /*
     * 功能：出队
     * 参数：
     *   out_value：输出参数，返回出队元素
     * 返回值：成功返回 true；空队列返回 false
     */
    bool dequeue(int& out_value) {
        if (empty()) return false;
        out_value = data_[head_];
        head_ = (head_ + 1) % max_size_;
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

    CircularQueue qu(max_size);
    for (int i = 0; i < q; ++i) {
        std::string op;
        std::cin >> op;

        if (op == "enqueue") {
            int x = 0;
            std::cin >> x;
            if (!qu.enqueue(x)) {
                std::cout << "ERROR\n";
            }
        } else if (op == "dequeue") {
            int v = 0;
            if (!qu.dequeue(v)) {
                std::cout << "ERROR\n";
            } else {
                std::cout << v << "\n";
            }
        } else if (op == "front") {
            int v = 0;
            if (!qu.front(v)) {
                std::cout << "ERROR\n";
            } else {
                std::cout << v << "\n";
            }
        } else if (op == "size") {
            std::cout << qu.size() << "\n";
        } else if (op == "empty") {
            std::cout << (qu.empty() ? "YES\n" : "NO\n");
        } else if (op == "full") {
            std::cout << (qu.full() ? "YES\n" : "NO\n");
        } else {
            std::cout << "ERROR\n";
        }
    }

    return 0;
}
