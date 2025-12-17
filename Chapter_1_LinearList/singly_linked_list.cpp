/*
 * 文件名：singly_linked_list.cpp
 * 功能：带头结点的单链表实现（建表、查找、插入、删除、输出等）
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
 *     find value         （输出 value 第一次出现的位置；不存在输出 0）
 *     len                （输出表长）
 *     empty              （输出 YES/NO）
 *     print              （输出当前表元素，空表输出 EMPTY）
 *
 * 输出格式：
 *   对需要输出的操作逐行输出结果；非法位置输出 ERROR。
 */

#include <iostream>
#include <string>

class SinglyLinkedList {
private:
    struct Node {
        int value = 0;
        Node* next = nullptr;
    };

public:
    /*
     * 功能：构造带头结点的单链表（初始为空表）
     * 参数：无
     * 返回值：无
     */
    SinglyLinkedList() {
        head_ = new Node();
        head_->next = nullptr;
        length_ = 0;
    }

    /*
     * 功能：析构函数，释放链表全部结点
     * 参数：无
     * 返回值：无
     */
    ~SinglyLinkedList() {
        clear();
        delete head_;
        head_ = nullptr;
    }

    /*
     * 功能：用尾插法建立链表（保持输入顺序）
     * 参数：
     *   values：数组首地址
     *   n：元素个数
     * 返回值：无
     */
    void build_by_tail_insert(const int* values, int n) {
        clear();
        Node* tail = head_;
        for (int i = 0; i < n; ++i) {
            Node* node = new Node();
            node->value = values[i];
            node->next = nullptr;
            tail->next = node;
            tail = node;
            ++length_;
        }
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
     * 功能：判断是否为空表
     * 参数：无
     * 返回值：空表返回 true，否则返回 false
     */
    bool empty() const {
        return length_ == 0;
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

        Node* prev = head_;
        for (int i = 1; i < pos_1_based; ++i) {
            prev = prev->next;
        }

        Node* node = new Node();
        node->value = value;
        node->next = prev->next;
        prev->next = node;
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

        Node* prev = head_;
        for (int i = 1; i < pos_1_based; ++i) {
            prev = prev->next;
        }

        Node* target = prev->next;
        prev->next = target->next;
        delete target;
        --length_;
        return true;
    }

    /*
     * 功能：按位置取值（1-based）
     * 参数：
     *   pos_1_based：取值位置（1..length）
     *   out_value：输出参数，返回对应元素值
     * 返回值：取值成功返回 true；位置非法返回 false
     */
    bool get_at(int pos_1_based, int& out_value) const {
        if (pos_1_based < 1 || pos_1_based > length_) {
            return false;
        }
        Node* cur = head_->next;
        for (int i = 1; i < pos_1_based; ++i) {
            cur = cur->next;
        }
        out_value = cur->value;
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
        Node* cur = head_->next;
        for (int i = 1; i < pos_1_based; ++i) {
            cur = cur->next;
        }
        cur->value = value;
        return true;
    }

    /*
     * 功能：查找元素第一次出现的位置（顺序遍历）
     * 参数：
     *   value：待查找元素值
     * 返回值：若存在返回 1-based 位置；不存在返回 0
     */
    int locate_first(int value) const {
        Node* cur = head_->next;
        int pos = 1;
        while (cur != nullptr) {
            if (cur->value == value) {
                return pos;
            }
            cur = cur->next;
            ++pos;
        }
        return 0;
    }

    /*
     * 功能：输出链表元素
     * 参数：
     *   out：输出流
     * 返回值：无
     */
    void print(std::ostream& out) const {
        if (length_ == 0) {
            out << "EMPTY\n";
            return;
        }
        Node* cur = head_->next;
        bool first = true;
        while (cur != nullptr) {
            if (!first) out << ' ';
            first = false;
            out << cur->value;
            cur = cur->next;
        }
        out << "\n";
    }

private:
    /*
     * 功能：清空链表（保留头结点）
     * 参数：无
     * 返回值：无
     */
    void clear() {
        Node* cur = head_->next;
        while (cur != nullptr) {
            Node* next = cur->next;
            delete cur;
            cur = next;
        }
        head_->next = nullptr;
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

    int* values = nullptr;
    if (n > 0) {
        values = new int[n];
        for (int i = 0; i < n; ++i) {
            std::cin >> values[i];
        }
    }

    SinglyLinkedList list;
    if (n > 0) {
        list.build_by_tail_insert(values, n);
        delete[] values;
        values = nullptr;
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
        } else if (op == "find") {
            int value = 0;
            std::cin >> value;
            std::cout << list.locate_first(value) << "\n";
        } else if (op == "len") {
            std::cout << list.length() << "\n";
        } else if (op == "empty") {
            std::cout << (list.empty() ? "YES\n" : "NO\n");
        } else if (op == "print") {
            list.print(std::cout);
        } else {
            std::cout << "ERROR\n";
        }
    }

    return 0;
}
