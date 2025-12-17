/*
 * 文件名：expression_infix_to_postfix.cpp
 * 功能：中缀表达式转后缀表达式（逆波兰表达式，栈的经典应用）
 *
 * 支持运算符：
 *   + - * / 以及括号 ( )
 *
 * 约定：
 *   - 操作数为非负整数（可多位）
 *   - 输入可含空格
 *   - 表达式合法
 *
 * 输入格式：
 *   一行字符串：中缀表达式
 *
 * 输出格式：
 *   一行字符串：后缀表达式（token 之间用单个空格分隔）
 */

#include <iostream>
#include <string>
#include <vector>
#include <cctype>

/*
 * 功能：获取运算符优先级
 * 参数：
 *   op：运算符字符
 * 返回值：优先级数值（越大优先级越高）
 */
static int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

/*
 * 功能：判断字符是否为四则运算符
 * 参数：
 *   c：待判断字符
 * 返回值：是运算符返回 true，否则返回 false
 */
static bool is_op(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::getline(std::cin, s);
    if (!std::cin.good() && s.empty()) return 0;

    std::vector<char> ops;
    std::vector<std::string> output;

    for (size_t i = 0; i < s.size(); ) {
        if (std::isspace(static_cast<unsigned char>(s[i]))) {
            ++i;
            continue;
        }

        if (std::isdigit(static_cast<unsigned char>(s[i]))) {
            long long value = 0;
            size_t j = i;
            while (j < s.size() && std::isdigit(static_cast<unsigned char>(s[j]))) {
                value = value * 10 + (s[j] - '0');
                ++j;
            }
            output.push_back(std::to_string(value));
            i = j;
            continue;
        }

        char c = s[i];
        if (c == '(') {
            ops.push_back(c);
            ++i;
            continue;
        }
        if (c == ')') {
            while (!ops.empty() && ops.back() != '(') {
                output.push_back(std::string(1, ops.back()));
                ops.pop_back();
            }
            if (!ops.empty() && ops.back() == '(') ops.pop_back();
            ++i;
            continue;
        }

        if (is_op(c)) {
            while (!ops.empty() && is_op(ops.back()) && precedence(ops.back()) >= precedence(c)) {
                output.push_back(std::string(1, ops.back()));
                ops.pop_back();
            }
            ops.push_back(c);
            ++i;
            continue;
        }

        ++i;
    }

    while (!ops.empty()) {
        if (ops.back() != '(') {
            output.push_back(std::string(1, ops.back()));
        }
        ops.pop_back();
    }

    for (size_t k = 0; k < output.size(); ++k) {
        if (k) std::cout << ' ';
        std::cout << output[k];
    }
    std::cout << "\n";
    return 0;
}
