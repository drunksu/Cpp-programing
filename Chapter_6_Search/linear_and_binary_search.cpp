/*
 * 文件名：linear_and_binary_search.cpp
 * 功能：静态搜索对比：线性查找与折半查找，并提供成功/不成功 ASL 的计算
 *
 * 输入格式：
 *   n
 *   a1 a2 ... an
 *   q
 *   接下来 q 行操作：
 *     linear x        在原数组上做线性查找，输出：pos comparisons（pos 为 1-based；0 表示不存在）
 *     binary x        在排序后的数组上做折半查找，输出：pos comparisons（pos 为 1-based；0 表示不存在）
 *     lower_bound x   在排序数组上输出第一个 >= x 的位置（1-based，可为 n+1）
 *     upper_bound x   在排序数组上输出第一个 > x 的位置（1-based，可为 n+1）
 *     asl_linear      输出线性查找成功/不成功 ASL（均匀假设）
 *     asl_binary      输出折半查找成功/不成功 ASL（按各元素/各间隙等概率）
 *     print_sorted    输出排序后的数组
 *
 * 输出格式：
 *   按操作要求输出；非法操作输出 ERROR。
 */

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

/*
 * 功能：线性查找（返回 1-based 位置，0 表示不存在），并统计比较次数
 */
static int linear_search_1_based(const std::vector<long long>& a, long long x, int& comparisons) {
    comparisons = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        ++comparisons;
        if (a[i] == x) return static_cast<int>(i) + 1;
    }
    return 0;
}

/*
 * 功能：折半查找（在有序数组上），返回 1-based 位置，0 表示不存在
 */
static int binary_search_1_based(const std::vector<long long>& a, long long x, int& comparisons) {
    comparisons = 0;
    int l = 0;
    int r = static_cast<int>(a.size()) - 1;
    while (l <= r) {
        int m = l + (r - l) / 2;
        ++comparisons;
        if (a[m] == x) return m + 1;
        if (a[m] < x) l = m + 1;
        else r = m - 1;
    }
    return 0;
}

/*
 * 功能：线性查找成功 ASL（均匀假设）
 */
static double asl_linear_success_uniform(int n) {
    if (n <= 0) return 0.0;
    return (static_cast<double>(n) + 1.0) / 2.0;
}

/*
 * 功能：线性查找不成功 ASL（均匀假设）
 */
static double asl_linear_unsuccess_uniform(int n) {
    return static_cast<double>(n);
}

/*
 * 功能：折半查找“命中某下标”的比较次数（按算法过程模拟）
 */
static int comparisons_binary_search_success_for_index(int n, int idx) {
    int l = 0;
    int r = n - 1;
    int comparisons = 0;
    while (l <= r) {
        int m = l + (r - l) / 2;
        ++comparisons;
        if (m == idx) return comparisons;
        if (m < idx) l = m + 1;
        else r = m - 1;
    }
    return comparisons;
}

/*
 * 功能：折半查找“不成功”比较次数（将目标视为落在 gap 这个间隙）
 * 说明：
 *   gap = 0 表示目标小于最小值；gap = n 表示目标大于最大值；
 *   其余 gap 表示目标在 a[gap-1] 与 a[gap] 之间。
 */
static int comparisons_binary_search_unsuccess_for_gap(int n, int gap) {
    int l = 0;
    int r = n - 1;
    int comparisons = 0;
    while (l <= r) {
        int m = l + (r - l) / 2;
        ++comparisons;
        if (m < gap) l = m + 1;
        else r = m - 1;
    }
    return comparisons;
}

/*
 * 功能：折半查找成功 ASL（对 n 个元素等概率成功）
 */
static double asl_binary_success_uniform(int n) {
    if (n <= 0) return 0.0;
    long long total = 0;
    for (int i = 0; i < n; ++i) total += comparisons_binary_search_success_for_index(n, i);
    return static_cast<double>(total) / static_cast<double>(n);
}

/*
 * 功能：折半查找不成功 ASL（对 n+1 个间隙等概率不成功）
 */
static double asl_binary_unsuccess_uniform(int n) {
    if (n <= 0) return 0.0;
    long long total = 0;
    for (int gap = 0; gap <= n; ++gap) total += comparisons_binary_search_unsuccess_for_gap(n, gap);
    return static_cast<double>(total) / static_cast<double>(n + 1);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) return 0;
    std::vector<long long> a(static_cast<size_t>(n));
    for (int i = 0; i < n; ++i) std::cin >> a[i];

    std::vector<long long> sorted = a;
    std::sort(sorted.begin(), sorted.end());

    int q = 0;
    std::cin >> q;
    for (int i = 0; i < q; ++i) {
        std::string op;
        std::cin >> op;
        if (op == "linear") {
            long long x = 0;
            std::cin >> x;
            int cmp = 0;
            int pos = linear_search_1_based(a, x, cmp);
            std::cout << pos << " " << cmp << "\n";
        } else if (op == "binary") {
            long long x = 0;
            std::cin >> x;
            int cmp = 0;
            int pos = binary_search_1_based(sorted, x, cmp);
            std::cout << pos << " " << cmp << "\n";
        } else if (op == "lower_bound") {
            long long x = 0;
            std::cin >> x;
            int pos = static_cast<int>(std::lower_bound(sorted.begin(), sorted.end(), x) - sorted.begin()) + 1;
            std::cout << pos << "\n";
        } else if (op == "upper_bound") {
            long long x = 0;
            std::cin >> x;
            int pos = static_cast<int>(std::upper_bound(sorted.begin(), sorted.end(), x) - sorted.begin()) + 1;
            std::cout << pos << "\n";
        } else if (op == "asl_linear") {
            std::cout << asl_linear_success_uniform(n) << " " << asl_linear_unsuccess_uniform(n) << "\n";
        } else if (op == "asl_binary") {
            std::cout << asl_binary_success_uniform(n) << " " << asl_binary_unsuccess_uniform(n) << "\n";
        } else if (op == "print_sorted") {
            if (sorted.empty()) {
                std::cout << "EMPTY\n";
                continue;
            }
            for (size_t j = 0; j < sorted.size(); ++j) {
                if (j) std::cout << ' ';
                std::cout << sorted[j];
            }
            std::cout << "\n";
        } else {
            std::cout << "ERROR\n";
        }
    }
    return 0;
}

