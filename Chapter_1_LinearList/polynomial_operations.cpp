/*
 * 文件名：polynomial_operations.cpp
 * 功能：稀疏多项式的链表表示与运算（加/减/乘/求值）
 *
 * 多项式表示：
 *   每一项为 (coef, exp)，并保持按 exp 升序存储；同指数项合并；系数为 0 的项删除。
 *
 * 输入格式：
 *   m
 *   c1 e1
 *   ...
 *   cm em            （多项式 A 的 m 项）
 *   n
 *   d1 f1
 *   ...
 *   dn fn            （多项式 B 的 n 项）
 *   q
 *   接下来 q 行，每行一个操作：
 *     add            （输出 A + B）
 *     sub            （输出 A - B）
 *     mul            （输出 A * B）
 *     evalA x        （输出 A(x)）
 *     evalB x        （输出 B(x)）
 *
 * 输出格式：
 *   对 add/sub/mul：输出结果多项式为：
 *     k
 *     coef1 exp1
 *     ...
 *     coefk expk
 *   对 evalA/evalB：输出一个整数值（使用 long long 计算，可能溢出由使用者自行控制输入规模）。
 */

#include <iostream>
#include <algorithm>
#include <string>
#include <unordered_map>
#include <vector>

class Polynomial {
private:
    struct Node {
        long long coef = 0;
        int exp = 0;
        Node* next = nullptr;
    };

public:
    /*
     * 功能：构造空多项式（带头结点）
     * 参数：无
     * 返回值：无
     */
    Polynomial() {
        head_ = new Node();
        head_->next = nullptr;
    }

    /*
     * 功能：拷贝构造（深拷贝链表结点）
     * 参数：
     *   other：被拷贝对象
     * 返回值：无
     */
    Polynomial(const Polynomial& other) {
        head_ = new Node();
        head_->next = nullptr;
        Node* tail = head_;
        for (Node* cur = other.head_->next; cur != nullptr; cur = cur->next) {
            Node* node = new Node();
            node->coef = cur->coef;
            node->exp = cur->exp;
            node->next = nullptr;
            tail->next = node;
            tail = node;
        }
    }

    /*
     * 功能：赋值运算（深拷贝）
     * 参数：
     *   other：被赋值对象
     * 返回值：当前对象引用
     */
    Polynomial& operator=(const Polynomial& other) {
        if (this == &other) return *this;
        clear();
        Node* tail = head_;
        for (Node* cur = other.head_->next; cur != nullptr; cur = cur->next) {
            Node* node = new Node();
            node->coef = cur->coef;
            node->exp = cur->exp;
            node->next = nullptr;
            tail->next = node;
            tail = node;
        }
        return *this;
    }

    /*
     * 功能：析构函数，释放链表结点
     * 参数：无
     * 返回值：无
     */
    ~Polynomial() {
        clear();
        delete head_;
        head_ = nullptr;
    }

    /*
     * 功能：插入一项 (coef, exp)，并保持按 exp 升序；若同指数则合并系数
     * 参数：
     *   coef：系数
     *   exp：指数（通常为非负整数）
     * 返回值：无
     */
    void insert_term(long long coef, int exp) {
        if (coef == 0) return;

        Node* prev = head_;
        Node* cur = head_->next;
        while (cur != nullptr && cur->exp < exp) {
            prev = cur;
            cur = cur->next;
        }

        if (cur != nullptr && cur->exp == exp) {
            cur->coef += coef;
            if (cur->coef == 0) {
                prev->next = cur->next;
                delete cur;
            }
            return;
        }

        Node* node = new Node();
        node->coef = coef;
        node->exp = exp;
        node->next = cur;
        prev->next = node;
    }

    /*
     * 功能：多项式加法，返回 A + B
     * 参数：
     *   other：加数多项式
     * 返回值：结果多项式
     */
    Polynomial add(const Polynomial& other) const {
        Polynomial res;
        Node* a = head_->next;
        Node* b = other.head_->next;
        while (a != nullptr || b != nullptr) {
            if (b == nullptr || (a != nullptr && a->exp < b->exp)) {
                res.insert_term(a->coef, a->exp);
                a = a->next;
            } else if (a == nullptr || b->exp < a->exp) {
                res.insert_term(b->coef, b->exp);
                b = b->next;
            } else {
                res.insert_term(a->coef + b->coef, a->exp);
                a = a->next;
                b = b->next;
            }
        }
        return res;
    }

    /*
     * 功能：多项式减法，返回 A - B
     * 参数：
     *   other：减数多项式
     * 返回值：结果多项式
     */
    Polynomial sub(const Polynomial& other) const {
        Polynomial res;
        Node* a = head_->next;
        Node* b = other.head_->next;
        while (a != nullptr || b != nullptr) {
            if (b == nullptr || (a != nullptr && a->exp < b->exp)) {
                res.insert_term(a->coef, a->exp);
                a = a->next;
            } else if (a == nullptr || b->exp < a->exp) {
                res.insert_term(-b->coef, b->exp);
                b = b->next;
            } else {
                res.insert_term(a->coef - b->coef, a->exp);
                a = a->next;
                b = b->next;
            }
        }
        return res;
    }

    /*
     * 功能：多项式乘法，返回 A * B
     * 参数：
     *   other：乘数多项式
     * 返回值：结果多项式
     */
    Polynomial mul(const Polynomial& other) const {
        /*
         * 关键步骤：
         *   两两相乘会产生同指数的累加，本实现先用哈希表按指数累加系数，
         *   再将 (exp, coef) 整理排序并构建成有序链表。
         */
        std::unordered_map<int, long long> acc;
        for (Node* a = head_->next; a != nullptr; a = a->next) {
            for (Node* b = other.head_->next; b != nullptr; b = b->next) {
                acc[a->exp + b->exp] += a->coef * b->coef;
            }
        }
        Polynomial res;
        std::vector<std::pair<int, long long>> terms;
        terms.reserve(acc.size());
        for (const auto& kv : acc) {
            if (kv.second != 0) {
                terms.push_back({kv.first, kv.second});
            }
        }
        std::sort(terms.begin(), terms.end(), [](const auto& x, const auto& y) {
            return x.first < y.first;
        });
        for (const auto& t : terms) {
            res.insert_term(t.second, t.first);
        }
        return res;
    }

    /*
     * 功能：多项式求值，计算 P(x)
     * 参数：
     *   x：自变量
     * 返回值：计算结果（long long）
     */
    long long eval(long long x) const {
        long long res = 0;
        for (Node* cur = head_->next; cur != nullptr; cur = cur->next) {
            res += cur->coef * pow_int(x, cur->exp);
        }
        return res;
    }

    /*
     * 功能：输出多项式（按 exp 升序）
     * 参数：
     *   out：输出流
     * 返回值：无
     */
    void print(std::ostream& out) const {
        int k = 0;
        for (Node* cur = head_->next; cur != nullptr; cur = cur->next) {
            ++k;
        }
        out << k << "\n";
        for (Node* cur = head_->next; cur != nullptr; cur = cur->next) {
            out << cur->coef << " " << cur->exp << "\n";
        }
    }

private:
    /*
     * 功能：整数幂计算 base^exp（快速幂）
     * 参数：
     *   base：底数
     *   exp：非负指数
     * 返回值：base 的 exp 次幂
     */
    static long long pow_int(long long base, int exp) {
        long long res = 1;
        long long cur = base;
        int e = exp;
        while (e > 0) {
            if (e & 1) res *= cur;
            cur *= cur;
            e >>= 1;
        }
        return res;
    }

    /*
     * 功能：释放除头结点外的全部结点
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
    }

    Node* head_ = nullptr;
};

/*
 * 功能：从标准输入读取一个多项式
 * 参数：无
 * 返回值：读取到的多项式
 */
static Polynomial read_polynomial() {
    int m = 0;
    std::cin >> m;
    Polynomial p;
    for (int i = 0; i < m; ++i) {
        long long coef = 0;
        int exp = 0;
        std::cin >> coef >> exp;
        p.insert_term(coef, exp);
    }
    return p;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    if (!std::cin.good()) {
        return 0;
    }

    Polynomial a = read_polynomial();
    Polynomial b = read_polynomial();

    int q = 0;
    std::cin >> q;
    for (int i = 0; i < q; ++i) {
        std::string op;
        std::cin >> op;
        if (op == "add") {
            Polynomial c = a.add(b);
            c.print(std::cout);
        } else if (op == "sub") {
            Polynomial c = a.sub(b);
            c.print(std::cout);
        } else if (op == "mul") {
            Polynomial c = a.mul(b);
            c.print(std::cout);
        } else if (op == "evalA") {
            long long x = 0;
            std::cin >> x;
            std::cout << a.eval(x) << "\n";
        } else if (op == "evalB") {
            long long x = 0;
            std::cin >> x;
            std::cout << b.eval(x) << "\n";
        } else {
            std::cout << "ERROR\n";
        }
    }
    return 0;
}
