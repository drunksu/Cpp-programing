/*
 * 文件名：static_linked_list.cpp
 * 功能：静态链表（用数组模拟链表，游标作“指针”）的实现与典型操作演示
 *
 * 说明：
 *   静态链表用数组下标表示结点位置；每个结点包含 data 与 next（游标）。
 *   通过维护“备用链表”（空闲链表）来分配与回收结点。
 *
 * 输入格式：
 *   max_size          （数组容量，建议 >= 10）
 *   n
 *   a1 a2 ... an
 *   q
 *   接下来 q 行，每行一个操作：
 *     insert pos value   （在 1-based 的 pos 位置插入 value）
 *     erase pos          （删除 1-based 的 pos 位置元素）
 *     get pos            （输出 1-based 的 pos 位置元素）
 *     len                （输出表长）
 *     print              （输出当前表元素，空表输出 EMPTY）
 *
 * 输出格式：
 *   对需要输出的操作逐行输出结果；非法位置或空间不足输出 ERROR。
 */

#include <iostream>
#include <string>
#include <vector>

class StaticLinkedList {
private:
    struct Node {
        int data = 0;
        int next = 0;
    };

public:
    /*
     * 功能：构造静态链表并完成空闲链表与头结点初始化
     * 参数：
     *   max_size：数组容量（越大可容纳的结点越多）
     * 返回值：无
     */
    explicit StaticLinkedList(int max_size) : nodes_(max_size), max_size_(max_size) {
        init_space();
        init_list();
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
     * 返回值：插入成功返回 true；位置非法或空间不足返回 false
     */
    bool insert_at(int pos_1_based, int value) {
        if (pos_1_based < 1 || pos_1_based > length_ + 1) {
            return false;
        }
        int new_idx = malloc_node();
        if (new_idx == 0) {
            return false;
        }

        int prev = head_idx_;
        for (int i = 1; i < pos_1_based; ++i) {
            prev = nodes_[prev].next;
        }

        /*
         * 关键步骤：
         *   用数组下标模拟“指针修改”，完成 new_idx 的插入：
         *     new.next = prev.next
         *     prev.next = new
         */
        nodes_[new_idx].data = value;
        nodes_[new_idx].next = nodes_[prev].next;
        nodes_[prev].next = new_idx;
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

        int prev = head_idx_;
        for (int i = 1; i < pos_1_based; ++i) {
            prev = nodes_[prev].next;
        }

        int target = nodes_[prev].next;
        nodes_[prev].next = nodes_[target].next;
        free_node(target);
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
        int cur = nodes_[head_idx_].next;
        for (int i = 1; i < pos_1_based; ++i) {
            cur = nodes_[cur].next;
        }
        out_value = nodes_[cur].data;
        return true;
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
        int cur = nodes_[head_idx_].next;
        for (int i = 0; i < length_; ++i) {
            if (i) out << ' ';
            out << nodes_[cur].data;
            cur = nodes_[cur].next;
        }
        out << "\n";
    }

private:
    /*
     * 功能：初始化空闲链表（备用链表）
     * 参数：无
     * 返回值：无
     */
    void init_space() {
        if (max_size_ < 2) return;
        free_head_idx_ = 1;
        for (int i = 1; i < max_size_ - 1; ++i) {
            nodes_[i].next = i + 1;
        }
        nodes_[max_size_ - 1].next = 0;
    }

    /*
     * 功能：初始化数据链表的头结点（从空闲链表中取出一个结点作为头结点）
     * 参数：无
     * 返回值：无
     */
    void init_list() {
        head_idx_ = malloc_node();
        nodes_[head_idx_].next = 0;
        length_ = 0;
    }

    /*
     * 功能：从空闲链表分配一个结点下标
     * 参数：无
     * 返回值：成功返回结点下标；无可用空间返回 0
     */
    int malloc_node() {
        int idx = free_head_idx_;
        if (idx == 0) {
            return 0;
        }
        free_head_idx_ = nodes_[idx].next;
        nodes_[idx].next = 0;
        return idx;
    }

    /*
     * 功能：回收结点，将其插回空闲链表表头
     * 参数：
     *   idx：待回收结点下标
     * 返回值：无
     */
    void free_node(int idx) {
        nodes_[idx].next = free_head_idx_;
        free_head_idx_ = idx;
    }

    std::vector<Node> nodes_;
    int max_size_ = 0;

    int free_head_idx_ = 0;
    int head_idx_ = 0;
    int length_ = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int max_size = 0;
    if (!(std::cin >> max_size)) {
        return 0;
    }
    if (max_size <= 2) {
        return 0;
    }

    StaticLinkedList list(max_size);

    int n = 0;
    std::cin >> n;
    for (int i = 0; i < n; ++i) {
        int x = 0;
        std::cin >> x;
        if (!list.insert_at(list.length() + 1, x)) {
            std::cout << "ERROR\n";
            return 0;
        }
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
        } else if (op == "len") {
            std::cout << list.length() << "\n";
        } else if (op == "print") {
            list.print(std::cout);
        } else {
            std::cout << "ERROR\n";
        }
    }

    return 0;
}
