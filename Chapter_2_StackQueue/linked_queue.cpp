/*
 * 文件名：linked_queue.cpp
 * 功能：链式队列（链表实现队列，带队头/队尾指针）的实现与典型操作演示
 *
 * 输入格式：
 *   q
 *   接下来 q 行，每行一个操作：
 *     enqueue x   （入队）
 *     dequeue     （出队并输出被弹出的元素）
 *     front       （输出队头元素）
 *     size        （输出队列元素个数）
 *     empty       （输出 YES/NO）
 *
 * 输出格式：
 *   dequeue/front/size/empty 按要求输出；
 *   若 dequeue/front 在空队列上执行输出 ERROR。
 */

#include <iostream>
#include <string>

class LinkedQueue {
private:
    struct Node {
        int value = 0;
        Node* next = nullptr;
    };

public:
    /*
     * 功能：构造空队列
     * 参数：无
     * 返回值：无
     */
    LinkedQueue() : head_(nullptr), tail_(nullptr), size_(0) {}

    /*
     * 功能：析构，释放全部结点
     * 参数：无
     * 返回值：无
     */
    ~LinkedQueue() { clear(); }

    /*
     * 功能：判断是否为空队列
     * 参数：无
     * 返回值：空队列返回 true，否则返回 false
     */
    bool empty() const { return size_ == 0; }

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
     * 返回值：无
     */
    void enqueue(int x) {
        Node* node = new Node();
        node->value = x;
        node->next = nullptr;

        if (tail_ == nullptr) {
            head_ = tail_ = node;
        } else {
            tail_->next = node;
            tail_ = node;
        }
        ++size_;
    }

    /*
     * 功能：取队头元素
     * 参数：
     *   out_value：输出参数，返回队头元素
     * 返回值：成功返回 true；空队列返回 false
     */
    bool front(int& out_value) const {
        if (empty()) return false;
        out_value = head_->value;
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
        Node* node = head_;
        out_value = node->value;
        head_ = head_->next;
        if (head_ == nullptr) {
            tail_ = nullptr;
        }
        delete node;
        --size_;
        return true;
    }

private:
    /*
     * 功能：清空队列
     * 参数：无
     * 返回值：无
     */
    void clear() {
        Node* cur = head_;
        while (cur != nullptr) {
            Node* next = cur->next;
            delete cur;
            cur = next;
        }
        head_ = nullptr;
        tail_ = nullptr;
        size_ = 0;
    }

    Node* head_;
    Node* tail_;
    int size_;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q = 0;
    if (!(std::cin >> q)) return 0;

    LinkedQueue qu;
    for (int i = 0; i < q; ++i) {
        std::string op;
        std::cin >> op;

        if (op == "enqueue") {
            int x = 0;
            std::cin >> x;
            qu.enqueue(x);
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
        } else {
            std::cout << "ERROR\n";
        }
    }

    return 0;
}

