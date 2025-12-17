/*
 * 文件名：heap_and_heapsort.cpp
 * 功能：堆（完全二叉树的顺序存储）实现：建堆、插入、删除堆顶、堆排序
 *
 * 说明：
 *   - 本文件实现“大根堆”（最大堆），满足父结点 >= 子结点
 *   - 堆用数组顺序存储（1-based 下标更便于计算父子关系）
 *     parent = i/2, left = 2i, right = 2i+1
 *
 * 输入格式：
 *   n
 *   a1 a2 ... an
 *   q
 *   接下来 q 行操作：
 *     push x        （插入 x）
 *     top           （输出堆顶）
 *     pop           （删除并输出堆顶）
 *     heapsort      （输出当前堆中元素的升序序列，不改变原堆）
 *     size          （输出堆大小）
 *     empty         （输出 YES/NO）
 *
 * 输出格式：
 *   top/pop/size/empty/heapsort 按要求输出；
 *   若 top/pop 在空堆上执行输出 ERROR。
 */

#include <iostream>
#include <string>
#include <vector>

class MaxHeap {
public:
    /*
     * 功能：用给定数组建堆（O(n)）
     * 参数：
     *   a：初始元素（0-based）
     * 返回值：无
     */
    explicit MaxHeap(const std::vector<long long>& a) {
        heap_.reserve(a.size() + 1);
        heap_.push_back(0);
        for (long long x : a) heap_.push_back(x);
        size_ = static_cast<int>(a.size());
        build_heap();
    }

    /*
     * 功能：构造空堆
     * 参数：无
     * 返回值：无
     */
    MaxHeap() {
        heap_.push_back(0);
    }

    /*
     * 功能：判空
     * 参数：无
     * 返回值：空返回 true，否则 false
     */
    bool empty() const { return size_ == 0; }

    /*
     * 功能：堆大小
     * 参数：无
     * 返回值：元素个数
     */
    int size() const { return size_; }

    /*
     * 功能：取堆顶（最大值）
     * 参数：
     *   out：输出参数
     * 返回值：成功返回 true；空堆返回 false
     */
    bool top(long long& out) const {
        if (empty()) return false;
        out = heap_[1];
        return true;
    }

    /*
     * 功能：插入元素（上滤）
     * 参数：
     *   x：插入值
     * 返回值：无
     */
    void push(long long x) {
        heap_.push_back(x);
        ++size_;
        sift_up(size_);
    }

    /*
     * 功能：删除堆顶并返回（下滤）
     * 参数：
     *   out：输出参数
     * 返回值：成功返回 true；空堆返回 false
     */
    bool pop(long long& out) {
        if (empty()) return false;
        out = heap_[1];
        heap_[1] = heap_[size_];
        heap_.pop_back();
        --size_;
        if (size_ > 0) sift_down(1);
        return true;
    }

    /*
     * 功能：堆排序（升序），不改变原堆
     * 参数：无
     * 返回值：排序结果（升序）
     */
    std::vector<long long> heapsort_ascending() const {
        MaxHeap tmp;
        tmp.heap_ = heap_;
        tmp.size_ = size_;
        std::vector<long long> res;
        res.reserve(static_cast<size_t>(size_));

        while (!tmp.empty()) {
            long long x = 0;
            tmp.pop(x);
            res.push_back(x);
        }

        for (size_t i = 0, j = res.size(); i < j / 2; ++i) {
            long long t = res[i];
            res[i] = res[j - 1 - i];
            res[j - 1 - i] = t;
        }
        return res;
    }

private:
    /*
     * 功能：自底向上建堆
     * 参数：无
     * 返回值：无
     */
    void build_heap() {
        for (int i = size_ / 2; i >= 1; --i) {
            sift_down(i);
        }
    }

    /*
     * 功能：上滤（维护大根堆性质）
     * 参数：
     *   i：起始下标
     * 返回值：无
     */
    void sift_up(int i) {
        while (i > 1) {
            int p = i / 2;
            if (heap_[p] >= heap_[i]) break;
            long long t = heap_[p];
            heap_[p] = heap_[i];
            heap_[i] = t;
            i = p;
        }
    }

    /*
     * 功能：下滤（维护大根堆性质）
     * 参数：
     *   i：起始下标
     * 返回值：无
     */
    void sift_down(int i) {
        while (true) {
            int l = i * 2;
            int r = i * 2 + 1;
            int best = i;
            if (l <= size_ && heap_[l] > heap_[best]) best = l;
            if (r <= size_ && heap_[r] > heap_[best]) best = r;
            if (best == i) break;
            long long t = heap_[best];
            heap_[best] = heap_[i];
            heap_[i] = t;
            i = best;
        }
    }

    std::vector<long long> heap_;
    int size_ = 0;
};

/*
 * 功能：输出 long long 序列
 * 参数：
 *   a：序列
 * 返回值：无
 */
static void print_list(const std::vector<long long>& a) {
    if (a.empty()) {
        std::cout << "EMPTY\n";
        return;
    }
    for (size_t i = 0; i < a.size(); ++i) {
        if (i) std::cout << ' ';
        std::cout << a[i];
    }
    std::cout << "\n";
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) return 0;
    std::vector<long long> a;
    a.reserve(n);
    for (int i = 0; i < n; ++i) {
        long long x = 0;
        std::cin >> x;
        a.push_back(x);
    }

    MaxHeap heap(a);

    int q = 0;
    std::cin >> q;
    for (int i = 0; i < q; ++i) {
        std::string op;
        std::cin >> op;
        if (op == "push") {
            long long x = 0;
            std::cin >> x;
            heap.push(x);
        } else if (op == "top") {
            long long x = 0;
            if (!heap.top(x)) std::cout << "ERROR\n";
            else std::cout << x << "\n";
        } else if (op == "pop") {
            long long x = 0;
            if (!heap.pop(x)) std::cout << "ERROR\n";
            else std::cout << x << "\n";
        } else if (op == "heapsort") {
            print_list(heap.heapsort_ascending());
        } else if (op == "size") {
            std::cout << heap.size() << "\n";
        } else if (op == "empty") {
            std::cout << (heap.empty() ? "YES\n" : "NO\n");
        } else {
            std::cout << "ERROR\n";
        }
    }
    return 0;
}

