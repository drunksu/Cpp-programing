/*
 * 文件名：stack_simulate_recursion.cpp
 * 功能：用显式栈模拟递归（理解“递归调用依赖系统栈”）
 *
 * 示例任务：计算斐波那契数列 F(n)
 *   F(0)=0, F(1)=1, F(n)=F(n-1)+F(n-2)
 *
 * 说明：
 *   - 递归写法会在系统栈上保存返回点与局部状态
 *   - 本程序用自定义栈保存“调用帧”，模拟递归展开与回收过程
 *
 * 输入格式：
 *   n  （0 <= n <= 40）
 *
 * 输出格式：
 *   F(n)
 */

#include <iostream>
#include <vector>

struct Frame {
    int n = 0;
    int state = 0;
    long long a = 0;
    long long b = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) return 0;
    if (n < 0) return 0;

    std::vector<Frame> st;
    st.push_back(Frame{n, 0, 0, 0});

    long long ret = 0;
    while (!st.empty()) {
        Frame& f = st.back();

        if (f.n == 0) {
            ret = 0;
            st.pop_back();
            continue;
        }
        if (f.n == 1) {
            ret = 1;
            st.pop_back();
            continue;
        }

        if (f.state == 0) {
            f.state = 1;
            st.push_back(Frame{f.n - 1, 0, 0, 0});
            continue;
        }
        if (f.state == 1) {
            f.a = ret;
            f.state = 2;
            st.push_back(Frame{f.n - 2, 0, 0, 0});
            continue;
        }

        f.b = ret;
        ret = f.a + f.b;
        st.pop_back();
    }

    std::cout << ret << "\n";
    return 0;
}

