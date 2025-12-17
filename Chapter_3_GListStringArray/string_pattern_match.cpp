/*
 * 文件名：string_pattern_match.cpp
 * 功能：串的模式匹配：朴素匹配与 KMP 匹配，并输出 next 数组
 *
 * 说明：
 *   - 主串 S、模式串 P 均不含空格
 *   - 位置采用 1-based，未匹配输出 0
 *   - next 数组采用常见定义：
 *       next[0] = -1
 *       next[j] 表示当 P[j] 失配时，模式串指针应跳转到的位置
 *
 * 输入格式：
 *   S
 *   P
 *
 * 输出格式：
 *   第一行：naive(S,P) 的匹配起始位置（1-based，未匹配 0）
 *   第二行：kmp(S,P) 的匹配起始位置（1-based，未匹配 0）
 *   第三行：输出 next 数组（长度为 |P|，用空格分隔）
 */

#include <iostream>
#include <string>
#include <vector>

/*
 * 功能：朴素模式匹配（主串指针会回退）
 * 参数：
 *   s：主串
 *   p：模式串
 * 返回值：首次匹配起始位置（1-based），未匹配返回 0
 */
static int naive_match(const std::string& s, const std::string& p) {
    if (p.empty()) return 1;
    int n = static_cast<int>(s.size());
    int m = static_cast<int>(p.size());
    if (m > n) return 0;

    for (int i = 0; i + m <= n; ++i) {
        int j = 0;
        while (j < m && s[i + j] == p[j]) {
            ++j;
        }
        if (j == m) return i + 1;
    }
    return 0;
}

/*
 * 功能：构造 KMP 的 next 数组（next[0]=-1）
 * 参数：
 *   p：模式串
 * 返回值：next 数组
 */
static std::vector<int> build_next(const std::string& p) {
    int m = static_cast<int>(p.size());
    std::vector<int> next(m, -1);
    int j = 0;
    int k = -1;

    /*
     * 关键步骤：
     *   j 指向当前已知前缀末尾的下一个位置
     *   k 指向当前可用的“最长相等前后缀”的末尾位置
     *   当 p[j] 与 p[k] 不等时，k 依赖 next 回退，而 j 不回退
     */
    while (j + 1 < m) {
        if (k == -1 || p[j] == p[k]) {
            ++j;
            ++k;
            next[j] = k;
        } else {
            k = next[k];
        }
    }
    return next;
}

/*
 * 功能：KMP 模式匹配（主串指针不回退）
 * 参数：
 *   s：主串
 *   p：模式串
 *   next：模式串 next 数组
 * 返回值：首次匹配起始位置（1-based），未匹配返回 0
 */
static int kmp_match(const std::string& s, const std::string& p, const std::vector<int>& next) {
    if (p.empty()) return 1;
    int n = static_cast<int>(s.size());
    int m = static_cast<int>(p.size());
    int i = 0;
    int j = 0;

    while (i < n && j < m) {
        if (j == -1 || s[i] == p[j]) {
            ++i;
            ++j;
        } else {
            j = next[j];
        }
    }

    if (j == m) return i - m + 1;
    return 0;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s, p;
    if (!(std::cin >> s)) return 0;
    if (!(std::cin >> p)) return 0;

    std::vector<int> next = build_next(p);
    std::cout << naive_match(s, p) << "\n";
    std::cout << kmp_match(s, p, next) << "\n";

    for (int i = 0; i < static_cast<int>(next.size()); ++i) {
        if (i) std::cout << ' ';
        std::cout << next[i];
    }
    std::cout << "\n";
    return 0;
}

