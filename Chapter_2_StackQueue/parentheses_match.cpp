/*
 * 文件名：parentheses_match.cpp
 * 功能：括号匹配（栈的经典应用）
 *
 * 支持括号：
 *   () [] {}
 *
 * 输入格式：
 *   一行字符串 s（可包含任意字符，括号字符会参与匹配）
 *
 * 输出格式：
 *   YES  表示括号完全匹配
 *   NO   表示括号不匹配
 */

#include <iostream>
#include <string>
#include <vector>

/*
 * 功能：判断字符是否为左括号
 * 参数：
 *   c：待判断字符
 * 返回值：是左括号返回 true，否则返回 false
 */
static bool is_left(char c) {
    return c == '(' || c == '[' || c == '{';
}

/*
 * 功能：判断字符是否为右括号
 * 参数：
 *   c：待判断字符
 * 返回值：是右括号返回 true，否则返回 false
 */
static bool is_right(char c) {
    return c == ')' || c == ']' || c == '}';
}

/*
 * 功能：判断左右括号是否匹配
 * 参数：
 *   left：左括号字符
 *   right：右括号字符
 * 返回值：匹配返回 true，否则返回 false
 */
static bool match(char left, char right) {
    return (left == '(' && right == ')') || (left == '[' && right == ']') || (left == '{' && right == '}');
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::getline(std::cin, s);
    if (!std::cin.good() && s.empty()) return 0;

    std::vector<char> st;
    for (char c : s) {
        if (is_left(c)) {
            st.push_back(c);
        } else if (is_right(c)) {
            if (st.empty() || !match(st.back(), c)) {
                std::cout << "NO\n";
                return 0;
            }
            st.pop_back();
        }
    }

    std::cout << (st.empty() ? "YES\n" : "NO\n");
    return 0;
}
