/*
 * 文件名：hash_table_separate_chaining.cpp
 * 功能：拉链法（开散列）实现集合（Set）
 *
 * 说明：
 *   - 散列地址：h(key) = key mod m（对负数做了修正）
 *   - 每个槽位维护一个“桶”（这里用 vector 模拟链表）
 *   - 成功 ASL：在桶内顺序查找，平均比较次数为各桶内位置 (1..len) 的平均
 *   - 不成功 ASL：等概率落到任一槽位时，平均比较次数等于平均桶长 \alpha
 *
 * 输入格式：
 *   m n
 *   接下来 n 个 key（用于初始化插入）
 *   q
 *   接下来 q 行操作：
 *     insert x        插入（YES/NO）
 *     erase x         删除（YES/NO）
 *     find x          查询（YES/NO comparisons），comparisons 为桶内比较次数
 *     print           输出每个桶的内容
 *     asl_success     成功 ASL（对当前表内所有元素求平均比较次数）
 *     asl_unsuccess   不成功 ASL（平均桶长）
 *     size            当前元素个数
 *
 * 输出格式：
 *   按操作要求输出。
 */

#include <iostream>
#include <string>
#include <vector>

/*
 * 功能：取“非负模”（用于 key 可能为负的情况）
 */
static int mod_pos(long long x, int m) {
    long long r = x % m;
    if (r < 0) r += m;
    return static_cast<int>(r);
}

class ChainingHashSet {
public:
    /*
     * 功能：初始化 m 个桶
     */
    explicit ChainingHashSet(int m) : m_(m) {
        bucket_.assign(static_cast<size_t>(m_), std::vector<long long>());
    }

    /*
     * 功能：插入 key（若存在则不插入）
     */
    bool insert(long long key) {
        int idx = mod_pos(key, m_);
        for (long long v : bucket_[idx]) {
            if (v == key) return false;
        }
        bucket_[idx].push_back(key);
        ++size_;
        return true;
    }

    /*
     * 功能：删除 key
     */
    bool erase(long long key) {
        int idx = mod_pos(key, m_);
        auto& b = bucket_[idx];
        for (size_t i = 0; i < b.size(); ++i) {
            if (b[i] == key) {
                b[i] = b.back();
                b.pop_back();
                --size_;
                return true;
            }
        }
        return false;
    }

    /*
     * 功能：查询 key，并返回桶内比较次数 comparisons_out（可选）
     */
    bool contains(long long key, int* comparisons_out = nullptr) const {
        int idx = mod_pos(key, m_);
        int comparisons = 0;
        for (long long v : bucket_[idx]) {
            ++comparisons;
            if (v == key) {
                if (comparisons_out) *comparisons_out = comparisons;
                return true;
            }
        }
        if (comparisons_out) *comparisons_out = comparisons;
        return false;
    }

    /*
     * 功能：当前元素个数
     */
    int size() const { return size_; }

    /*
     * 功能：输出每个桶的内容（用于观察冲突分布）
     */
    void print_buckets() const {
        for (int i = 0; i < m_; ++i) {
            std::cout << i << ":";
            for (long long v : bucket_[i]) std::cout << " " << v;
            std::cout << "\n";
        }
    }

    /*
     * 功能：成功 ASL（等概率访问表内每个元素）
     */
    double asl_success() const {
        if (size_ == 0) return 0.0;
        long long total = 0;
        for (int i = 0; i < m_; ++i) {
            for (size_t j = 0; j < bucket_[i].size(); ++j) {
                total += static_cast<long long>(j + 1);
            }
        }
        return static_cast<double>(total) / static_cast<double>(size_);
    }

    /*
     * 功能：不成功 ASL（等概率落到任一桶，比较次数等于桶长）
     */
    double asl_unsuccess_by_start_index() const {
        if (m_ == 0) return 0.0;
        long long total = 0;
        for (int i = 0; i < m_; ++i) total += static_cast<long long>(bucket_[i].size());
        return static_cast<double>(total) / static_cast<double>(m_);
    }

private:
    int m_ = 0;
    std::vector<std::vector<long long>> bucket_;
    int size_ = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int m = 0, n = 0, q = 0;
    if (!(std::cin >> m >> n)) return 0;

    ChainingHashSet set(m);
    for (int i = 0; i < n; ++i) {
        long long x = 0;
        std::cin >> x;
        set.insert(x);
    }

    std::cin >> q;
    for (int i = 0; i < q; ++i) {
        std::string op;
        std::cin >> op;
        if (op == "insert") {
            long long x = 0;
            std::cin >> x;
            std::cout << (set.insert(x) ? "YES\n" : "NO\n");
        } else if (op == "erase") {
            long long x = 0;
            std::cin >> x;
            std::cout << (set.erase(x) ? "YES\n" : "NO\n");
        } else if (op == "find") {
            long long x = 0;
            std::cin >> x;
            int cmp = 0;
            bool ok = set.contains(x, &cmp);
            std::cout << (ok ? "YES " : "NO ") << cmp << "\n";
        } else if (op == "print") {
            set.print_buckets();
        } else if (op == "asl_success") {
            std::cout << set.asl_success() << "\n";
        } else if (op == "asl_unsuccess") {
            std::cout << set.asl_unsuccess_by_start_index() << "\n";
        } else if (op == "size") {
            std::cout << set.size() << "\n";
        } else {
            std::cout << "ERROR\n";
        }
    }
    return 0;
}
