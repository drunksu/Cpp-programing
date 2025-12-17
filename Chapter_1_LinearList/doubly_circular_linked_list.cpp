/*
 * 文件名：doubly_circular_linked_list.cpp
 * 功能：带头结点的双向循环链表实现（插入、删除、正反向遍历）
 *
 * 输入格式：
 *   n
 *   a1 a2 ... an
 *   q
 *   接下来 q 行，每行一个操作：
 *     insert pos value   （在 1-based 的 pos 位置插入 value）
 *     erase pos          （删除 1-based 的 pos 位置元素）
 *     get pos            （输出 1-based 的 pos 位置元素）
 *     set pos value      （将 1-based 的 pos 位置赋值为 value）
 *     len                （输出表长）
 *     print_f            （正向输出，空表输出 EMPTY）
 *     print_b            （反向输出，空表输出 EMPTY）
 *
 * 输出格式：
 *   对需要输出的操作逐行输出结果；非法位置输出 ERROR。
 */

#include <iostream>
#include <string>

class DoublyCircularList {
private:
    struct Node {
        int value = 0;
        Node* prev = nullptr;
        Node* next = nullptr;
    };

public:
    /*
     * 功能：构造带头结点的双向循环链表（初始为空表）
     * 参数：无
     * 返回值：无
     */
    DoublyCircularList() {
        head_ = new Node();
        head_->prev = head_;
        head_->next = head_;
        length_ = 0;
    }

    /*
     * 功能：析构函数，释放链表全部结点
     * 参数：无
     * 返回值：无
     */
    ~DoublyCircularList() {
        clear();
        delete head_;
        head_ = nullptr;
    }

    /*
     * 功能：获取当前表长
     * 参数：无
     * 返回值：表中元素个数
     */
    int length() const {
        return length_;
    }

    /*
     * 功能：按位置插入元素（1-based）
     * 参数：
     *   pos_1_based：插入位置（1..length+1）
     *   value：插入值
     * 返回值：插入成功返回 true；位置非法返回 false
     */
    bool insert_at(int pos_1_based, int value) {
        if (pos_1_based < 1 || pos_1_based > length_ + 1) {
            return false;
        }

        Node* next_node = node_at_position_or_head(pos_1_based);
        Node* prev_node = next_node->prev;

        Node* node = new Node();
        node->value = value;
        node->prev = prev_node;
        node->next = next_node;

        /*
         * 关键步骤：
         *   双向链表插入需要同时维护前驱与后继的双向指针关系，
         *   保证插入后 prev <-> node <-> next 的链路正确。
         */
        prev_node->next = node;
        next_node->prev = node;

        ++length_;
        return true;
    }

    /*
     * 功能：按位置删除元素（1-based）
     * 参数：
     *   pos_1_based：删除位置（1..length）
     * 返回值：删除成功返回 true；位置非法返回 false
     */
    bool erase_at(int pos_1_based) {
        if (pos_1_based < 1 || pos_1_based > length_) {
            return false;
        }
        Node* target = node_at(pos_1_based);
        Node* prev_node = target->prev;
        Node* next_node = target->next;

        /*
         * 关键步骤：
         *   删除结点只需把 target 的前驱与后继直接相连，
         *   再释放 target 即可。
         */
        prev_node->next = next_node;
        next_node->prev = prev_node;
        delete target;
        --length_;
        return true;
    }

    /*
     * 功能：按位置取值（1-based）
     * 参数：
     *   pos_1_based：取值位置（1..length）
     *   out_value：输出参数，返回元素值
     * 返回值：取值成功返回 true；位置非法返回 false
     */
    bool get_at(int pos_1_based, int& out_value) const {
        if (pos_1_based < 1 || pos_1_based > length_) {
            return false;
        }
        Node* node = node_at(pos_1_based);
        out_value = node->value;
        return true;
    }

    /*
     * 功能：按位置赋值（1-based）
     * 参数：
     *   pos_1_based：赋值位置（1..length）
     *   value：新值
     * 返回值：赋值成功返回 true；位置非法返回 false
     */
    bool set_at(int pos_1_based, int value) {
        if (pos_1_based < 1 || pos_1_based > length_) {
            return false;
        }
        Node* node = node_at(pos_1_based);
        node->value = value;
        return true;
    }

    /*
     * 功能：正向遍历输出链表
     * 参数：
     *   out：输出流
     * 返回值：无
     */
    void print_forward(std::ostream& out) const {
        if (length_ == 0) {
            out << "EMPTY\n";
            return;
        }
        Node* cur = head_->next;
        for (int i = 0; i < length_; ++i) {
            if (i) out << ' ';
            out << cur->value;
            cur = cur->next;
        }
        out << "\n";
    }

    /*
     * 功能：反向遍历输出链表
     * 参数：
     *   out：输出流
     * 返回值：无
     */
    void print_backward(std::ostream& out) const {
        if (length_ == 0) {
            out << "EMPTY\n";
            return;
        }
        Node* cur = head_->prev;
        for (int i = 0; i < length_; ++i) {
            if (i) out << ' ';
            out << cur->value;
            cur = cur->prev;
        }
        out << "\n";
    }

private:
    /*
     * 功能：返回第 pos_1_based 个结点指针（不含头结点）
     * 参数：
     *   pos_1_based：位置（1..length）
     * 返回值：对应结点指针
     */
    Node* node_at(int pos_1_based) const {
        Node* cur = head_->next;
        for (int i = 1; i < pos_1_based; ++i) {
            cur = cur->next;
        }
        return cur;
    }

    /*
     * 功能：用于插入定位：若插入到末尾则返回头结点，否则返回目标位置结点
     * 参数：
     *   pos_1_based：插入位置（1..length+1）
     * 返回值：作为“插入到其前面”的结点指针
     */
    Node* node_at_position_or_head(int pos_1_based) const {
        if (pos_1_based == length_ + 1) {
            return head_;
        }
        return node_at(pos_1_based);
    }

    /*
     * 功能：清空链表（保留头结点）
     * 参数：无
     * 返回值：无
     */
    void clear() {
        Node* cur = head_->next;
        while (cur != head_) {
            Node* next = cur->next;
            delete cur;
            cur = next;
        }
        head_->prev = head_;
        head_->next = head_;
        length_ = 0;
    }

    Node* head_ = nullptr;
    int length_ = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    DoublyCircularList list;
    for (int i = 0; i < n; ++i) {
        int x = 0;
        std::cin >> x;
        list.insert_at(list.length() + 1, x);
    }

    int q = 0;
    std::cin >> q;
    for (int i = 0; i < q; ++i) {
        std::string op;
        std::cin >> op;

        if (op == "insert") {
            int pos = 0, value = 0;
            std::cin >> pos >> value;
            if (!list.insert_at(pos, value)) {
                std::cout << "ERROR\n";
            }
        } else if (op == "erase") {
            int pos = 0;
            std::cin >> pos;
            if (!list.erase_at(pos)) {
                std::cout << "ERROR\n";
            }
        } else if (op == "get") {
            int pos = 0, value = 0;
            std::cin >> pos;
            if (!list.get_at(pos, value)) {
                std::cout << "ERROR\n";
            } else {
                std::cout << value << "\n";
            }
        } else if (op == "set") {
            int pos = 0, value = 0;
            std::cin >> pos >> value;
            if (!list.set_at(pos, value)) {
                std::cout << "ERROR\n";
            }
        } else if (op == "len") {
            std::cout << list.length() << "\n";
        } else if (op == "print_f") {
            list.print_forward(std::cout);
        } else if (op == "print_b") {
            list.print_backward(std::cout);
        } else {
            std::cout << "ERROR\n";
        }
    }

    return 0;
}
