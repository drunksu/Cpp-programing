/*
 * 文件名：string_basic_ops.cpp
 * 功能：串（定长顺序存储 SString）的基本操作：赋值、复制、比较、连接、求子串
 *
 * 说明：
 *   为贴合数据结构课程常见定义，本文件实现定长顺序串 SString：
 *   - 串内容存储在数组中
 *   - 记录当前长度
 *   - 最大长度为 MAXLEN
 *
 * 输入格式：
 *   q
 *   接下来 q 行操作（字符串不含空格）：
 *     assignA s          （A = s）
 *     assignB s          （B = s）
 *     copyAtoB           （B = A）
 *     compare            （输出 compare(A,B)：A<B 输出 -1，A==B 输出 0，A>B 输出 1）
 *     concat             （输出 C = A + B，随后输出 C）
 *     substrA pos len    （输出 A 的子串，pos 从 1 开始）
 *     substrB pos len    （输出 B 的子串，pos 从 1 开始）
 *     printA             （输出 A）
 *     printB             （输出 B）
 *     lenA               （输出 A 的长度）
 *     lenB               （输出 B 的长度）
 *
 * 输出格式：
 *   需要输出的操作按行输出结果；若 pos/len 非法或越界输出 ERROR。
 */

#include <iostream>
#include <string>

class SString {
public:
    /*
     * 功能：构造空串
     * 参数：无
     * 返回值：无
     */
    SString() : length_(0) {
        data_[0] = '\0';
    }

    /*
     * 功能：将 std::string 赋值给 SString
     * 参数：
     *   s：输入字符串（不含空字符）
     * 返回值：赋值成功返回 true；超出最大长度返回 false
     */
    bool assign(const std::string& s) {
        if (static_cast<int>(s.size()) > MAXLEN) return false;
        length_ = static_cast<int>(s.size());
        for (int i = 0; i < length_; ++i) {
            data_[i] = s[i];
        }
        data_[length_] = '\0';
        return true;
    }

    /*
     * 功能：复制另一个 SString
     * 参数：
     *   other：源串
     * 返回值：无
     */
    void copy_from(const SString& other) {
        length_ = other.length_;
        for (int i = 0; i <= length_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    /*
     * 功能：获取串长
     * 参数：无
     * 返回值：长度
     */
    int length() const { return length_; }

    /*
     * 功能：字典序比较（按字符逐位比较）
     * 参数：
     *   other：对比串
     * 返回值：小于返回 -1；等于返回 0；大于返回 1
     */
    int compare(const SString& other) const {
        int min_len = length_ < other.length_ ? length_ : other.length_;
        for (int i = 0; i < min_len; ++i) {
            if (data_[i] < other.data_[i]) return -1;
            if (data_[i] > other.data_[i]) return 1;
        }
        if (length_ < other.length_) return -1;
        if (length_ > other.length_) return 1;
        return 0;
    }

    /*
     * 功能：连接两个串：this + other
     * 参数：
     *   other：被连接串
     *   out：输出参数，返回连接结果
     * 返回值：连接成功返回 true；结果超长返回 false
     */
    bool concat(const SString& other, SString& out) const {
        if (length_ + other.length_ > MAXLEN) return false;
        out.length_ = length_ + other.length_;
        for (int i = 0; i < length_; ++i) out.data_[i] = data_[i];
        for (int j = 0; j < other.length_; ++j) out.data_[length_ + j] = other.data_[j];
        out.data_[out.length_] = '\0';
        return true;
    }

    /*
     * 功能：求子串
     * 参数：
     *   pos_1_based：起始位置（从 1 开始）
     *   len：子串长度
     *   out：输出参数，返回子串
     * 返回值：成功返回 true；参数非法或越界返回 false
     */
    bool substring(int pos_1_based, int len, SString& out) const {
        if (pos_1_based < 1 || len < 0) return false;
        if (pos_1_based > length_ + 1) return false;
        if (pos_1_based - 1 + len > length_) return false;
        out.length_ = len;
        for (int i = 0; i < len; ++i) {
            out.data_[i] = data_[(pos_1_based - 1) + i];
        }
        out.data_[len] = '\0';
        return true;
    }

    /*
     * 功能：以 C 风格字符串形式输出
     * 参数：
     *   out：输出流
     * 返回值：无
     */
    void print(std::ostream& out) const {
        out << data_ << "\n";
    }

private:
    static const int MAXLEN = 255;
    char data_[MAXLEN + 1];
    int length_;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q = 0;
    if (!(std::cin >> q)) return 0;

    SString a, b;
    for (int i = 0; i < q; ++i) {
        std::string op;
        std::cin >> op;

        if (op == "assignA") {
            std::string s;
            std::cin >> s;
            if (!a.assign(s)) std::cout << "ERROR\n";
        } else if (op == "assignB") {
            std::string s;
            std::cin >> s;
            if (!b.assign(s)) std::cout << "ERROR\n";
        } else if (op == "copyAtoB") {
            b.copy_from(a);
        } else if (op == "compare") {
            std::cout << a.compare(b) << "\n";
        } else if (op == "concat") {
            SString c;
            if (!a.concat(b, c)) std::cout << "ERROR\n";
            else c.print(std::cout);
        } else if (op == "substrA") {
            int pos = 0, len = 0;
            std::cin >> pos >> len;
            SString sub;
            if (!a.substring(pos, len, sub)) std::cout << "ERROR\n";
            else sub.print(std::cout);
        } else if (op == "substrB") {
            int pos = 0, len = 0;
            std::cin >> pos >> len;
            SString sub;
            if (!b.substring(pos, len, sub)) std::cout << "ERROR\n";
            else sub.print(std::cout);
        } else if (op == "printA") {
            a.print(std::cout);
        } else if (op == "printB") {
            b.print(std::cout);
        } else if (op == "lenA") {
            std::cout << a.length() << "\n";
        } else if (op == "lenB") {
            std::cout << b.length() << "\n";
        } else {
            std::cout << "ERROR\n";
        }
    }
    return 0;
}

