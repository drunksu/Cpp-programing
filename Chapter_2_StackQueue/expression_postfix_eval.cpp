/*
 * 文件名：expression_postfix_eval.cpp
 * 功能：后缀表达式（逆波兰表达式）求值（栈的经典应用）
 *
 * 支持运算符：
 *   + - * /
 *
 * 约定：
 *   - 操作数为整数（可为负数）
 *   - token 之间用空格分隔
 *   - 表达式合法
 *   - 除法为整数除法（向 0 取整，遵循 C++ 规则）
 *
 * 输入格式：
 *   一行字符串：后缀表达式（空格分隔 token）
 *
 * 输出格式：
 *   一个整数：表达式的计算结果
 */

#include <iostream>
#include <string>
#include <sstream>
#include <vector>

/*
 * 功能：判断 token 是否为运算符
 * 参数：
 *   t：token 字符串
 * 返回值：是运算符返回 true，否则返回 false
 */
static bool is_op_token(const std::string& t) {
    return t.size() == 1 && (t[0] == '+' || t[0] == '-' || t[0] == '*' || t[0] == '/');
}

/*
 * 功能：对两个操作数应用二元运算
 * 参数：
 *   a：左操作数
 *   b：右操作数
 *   op：运算符
 * 返回值：计算结果
 */
static long long apply_op(long long a, long long b, char op) {
    if (op == '+') return a + b;
    if (op == '-') return a - b;
    if (op == '*') return a * b;
    return a / b;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string line;
    std::getline(std::cin, line);
    if (!std::cin.good() && line.empty()) return 0;

    std::istringstream iss(line);
    std::vector<long long> st;
    std::string t;
    while (iss >> t) {
        if (!is_op_token(t)) {
            long long v = 0;
            std::istringstream vs(t);
            vs >> v;
            st.push_back(v);
            continue;
        }

        if (st.size() < 2) {
            std::cout << "ERROR\n";
            return 0;
        }
        long long b = st.back(); st.pop_back();
        long long a = st.back(); st.pop_back();
        st.push_back(apply_op(a, b, t[0]));
    }

    if (st.size() != 1) {
        std::cout << "ERROR\n";
        return 0;
    }

    std::cout << st.back() << "\n";
    return 0;
}
