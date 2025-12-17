/*
 * 文件名：seq_list.cpp
 * 功能：顺序表（顺序存储线性表）的完整实现与典型操作演示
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
#include <vector>
#include <string>

class SeqList {
public:
    /*
     * 功能：构造顺序表并预留容量（便于批量插入时减少扩容次数）
     * 参数：
     *   initial_capacity：预留容量
     * 返回值：无
     */
    explicit SeqList(int initial_capacity = 0) {
        data_.reserve(initial_capacity);
    }

    /*
     * 功能：获取当前表长
     * 参数：无
     * 返回值：表中元素个数
     */
    int length() const {
        return static_cast<int>(data_.size());
    }

    /*
     * 功能：判断是否为空表
     * 参数：无
     * 返回值：空表返回 true，否则返回 false
     */
    bool empty() const {
        return data_.empty();
    }

    /*
     * 功能：按位置插入元素
     * 参数：
     *   pos_1_based：插入位置（从 1 开始计数，允许插入到 length+1 表示尾插）
     *   value：待插入的元素值
     * 返回值：插入成功返回 true；位置非法返回 false
     */
    bool insert_at(int pos_1_based, int value) {
        if (pos_1_based < 1 || pos_1_based > length() + 1) {
            return false;
        }
        data_.insert(data_.begin() + (pos_1_based - 1), value);
        return true;
    }

    /*
     * 功能：按位置删除元素
     * 参数：
     *   pos_1_based：删除位置（从 1 开始计数）
     * 返回值：删除成功返回 true；位置非法返回 false
     */
    bool erase_at(int pos_1_based) {
        if (pos_1_based < 1 || pos_1_based > length()) {
            return false;
        }
        data_.erase(data_.begin() + (pos_1_based - 1));
        return true;
    }

    /*
     * 功能：按位置取值
     * 参数：
     *   pos_1_based：取值位置（从 1 开始计数）
     *   out_value：输出参数，返回该位置的元素值
     * 返回值：取值成功返回 true；位置非法返回 false
     */
    bool get_at(int pos_1_based, int& out_value) const {
        if (pos_1_based < 1 || pos_1_based > length()) {
            return false;
        }
        out_value = data_[pos_1_based - 1];
        return true;
    }

    /*
     * 功能：按位置赋值
     * 参数：
     *   pos_1_based：赋值位置（从 1 开始计数）
     *   value：新值
     * 返回值：赋值成功返回 true；位置非法返回 false
     */
    bool set_at(int pos_1_based, int value) {
        if (pos_1_based < 1 || pos_1_based > length()) {
            return false;
        }
        data_[pos_1_based - 1] = value;
        return true;
    }

    /*
     * 功能：顺序查找元素第一次出现的位置
     * 参数：
     *   value：待查找元素值
     * 返回值：若存在返回 1-based 位置；不存在返回 0
     */
    int locate_first(int value) const {
        for (int i = 0; i < length(); ++i) {
            if (data_[i] == value) {
                return i + 1;
            }
        }
        return 0;
    }

    /*
     * 功能：输出当前顺序表内容
     * 参数：
     *   out：输出流
     * 返回值：无
     */
    void print(std::ostream& out) const {
        if (data_.empty()) {
            out << "EMPTY\n";
            return;
        }
        for (int i = 0; i < length(); ++i) {
            if (i) out << ' ';
            out << data_[i];
        }
        out << "\n";
    }

private:
    std::vector<int> data_;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    SeqList list(n);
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

