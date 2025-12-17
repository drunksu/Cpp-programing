/*
 * 文件名：hash_table_open_addressing.cpp
 * 功能：开放定址（闭散列）实现集合（Set）——支持线性探查/二次探查/双散列
 *
 * 说明：
 *   - 散列地址：h(key) = key mod m（对负数做了修正）
 *   - 冲突处理：
 *       linear     : h_i = (h + i) mod m
 *       quadratic  : h_i = (h + i^2) mod m
 *       double     : h_i = (h + i * step) mod m，step = second_mod - (key mod second_mod)
 *   - 删除采用“墓碑标记 Deleted”，避免破坏探查链
 *
 * 输入格式：
 *   m probe second_mod n
 *   接下来 n 个 key（用于初始化插入）
 *   q
 *   接下来 q 行操作：
 *     insert x        插入（YES/NO）
 *     erase x         删除（YES/NO）
 *     find x          查询（YES/NO probes），probes 为本次探查次数
 *     print           打印表（占位符：# 空槽，D 墓碑）
 *     asl_success     计算成功 ASL（对当前表内所有元素求平均探查次数）
 *     asl_unsuccess   计算不成功 ASL（仅对 linear/quadratic；double 输出 ERROR）
 *     size            当前元素个数
 *
 * 输出格式：
 *   按操作要求输出。
 */

#include <iostream>
#include <string>
#include <vector>

enum class ProbeType { Linear, Quadratic, DoubleHash };

/*
 * 功能：解析探查策略字符串
 */
static ProbeType parse_probe_type(const std::string& s) {
    if (s == "linear") return ProbeType::Linear;
    if (s == "quadratic") return ProbeType::Quadratic;
    return ProbeType::DoubleHash;
}

/*
 * 功能：取“非负模”（用于 key 可能为负的情况）
 */
static int mod_pos(long long x, int m) {
    long long r = x % m;
    if (r < 0) r += m;
    return static_cast<int>(r);
}

class OpenAddressHashSet {
public:
    /*
     * 功能：初始化长度为 m 的散列表
     * 参数：
     *   type：探查策略
     *   second_mod：双散列的第二模数（一般取小于 m 的质数）
     */
    OpenAddressHashSet(int m, ProbeType type, int second_mod)
        : m_(m), type_(type), second_mod_(second_mod) {
        slot_.assign(static_cast<size_t>(m_), Slot());
    }

    /*
     * 功能：插入 key（若存在则不插入）
     */
    bool insert(long long key) {
        if (m_ == 0) return false;
        int pos = -1;
        if (!find_slot_for_insert(key, pos)) return false;
        if (pos < 0) return false;
        if (slot_[pos].state == State::Occupied && slot_[pos].key == key) return false;
        slot_[pos].key = key;
        slot_[pos].state = State::Occupied;
        ++size_;
        return true;
    }

    /*
     * 功能：查找 key，并返回本次探查次数 probes_out（可选）
     */
    bool contains(long long key, int* probes_out = nullptr) const {
        if (m_ == 0) return false;
        int probes = 0;
        for (int i = 0; i < m_; ++i) {
            int idx = probe_index(key, i);
            ++probes;
            if (slot_[idx].state == State::Empty) {
                if (probes_out) *probes_out = probes;
                return false;
            }
            if (slot_[idx].state == State::Occupied && slot_[idx].key == key) {
                if (probes_out) *probes_out = probes;
                return true;
            }
        }
        if (probes_out) *probes_out = probes;
        return false;
    }

    /*
     * 功能：删除 key（采用墓碑标记）
     */
    bool erase(long long key) {
        if (m_ == 0) return false;
        for (int i = 0; i < m_; ++i) {
            int idx = probe_index(key, i);
            if (slot_[idx].state == State::Empty) return false;
            if (slot_[idx].state == State::Occupied && slot_[idx].key == key) {
                slot_[idx].state = State::Deleted;
                --size_;
                return true;
            }
        }
        return false;
    }

    /*
     * 功能：当前表内元素个数
     */
    int size() const { return size_; }

    /*
     * 功能：输出当前表的槽位内容
     * 约定：# 为空槽；D 为墓碑；否则为 key
     */
    void print_table() const {
        for (int i = 0; i < m_; ++i) {
            if (i) std::cout << ' ';
            if (slot_[i].state == State::Occupied) std::cout << slot_[i].key;
            else if (slot_[i].state == State::Deleted) std::cout << "D";
            else std::cout << "#";
        }
        std::cout << "\n";
    }

    /*
     * 功能：成功 ASL（对当前表中所有元素求平均探查次数）
     */
    double asl_success() const {
        std::vector<long long> keys = occupied_keys();
        if (keys.empty()) return 0.0;
        long long total = 0;
        for (long long k : keys) {
            int probes = 0;
            contains(k, &probes);
            total += probes;
        }
        return static_cast<double>(total) / static_cast<double>(keys.size());
    }

    /*
     * 功能：不成功 ASL（对每个“起始地址”计算，取平均）
     * 说明：对 double hash，失败 ASL 依赖每个 key 的步长，无法仅按起始地址平均，因此返回 -1
     */
    double asl_unsuccess_by_start_index() const {
        if (m_ == 0) return 0.0;
        if (type_ == ProbeType::DoubleHash) return -1.0;
        long long total = 0;
        for (int start = 0; start < m_; ++start) {
            int probes = 0;
            for (int step = 0; step < m_; ++step) {
                int idx = (type_ == ProbeType::Linear)
                              ? (start + step) % m_
                              : (start + step * step) % m_;
                ++probes;
                if (slot_[idx].state == State::Empty) break;
            }
            total += probes;
        }
        return static_cast<double>(total) / static_cast<double>(m_);
    }

private:
    enum class State { Empty, Occupied, Deleted };
    struct Slot {
        long long key = 0;
        State state = State::Empty;
    };

    /*
     * 功能：根据探查策略得到第 i 次探查的槽位下标
     */
    int probe_index(long long key, int i) const {
        int h1 = mod_pos(key, m_);
        if (type_ == ProbeType::Linear) return (h1 + i) % m_;
        if (type_ == ProbeType::Quadratic) return (h1 + i * i) % m_;
        int step = second_hash_step(key);
        return (h1 + i * step) % m_;
    }

    /*
     * 功能：双散列第二散列的步长计算
     */
    int second_hash_step(long long key) const {
        int modv = second_mod_;
        if (modv <= 1) modv = m_ - 1;
        int r = mod_pos(key, modv);
        int step = modv - r;
        if (step == 0) step = 1;
        return step;
    }

    /*
     * 功能：寻找插入位置（优先复用墓碑；若 key 已存在返回其槽位）
     */
    bool find_slot_for_insert(long long key, int& pos_out) {
        int first_deleted = -1;
        for (int i = 0; i < m_; ++i) {
            int idx = probe_index(key, i);
            if (slot_[idx].state == State::Occupied && slot_[idx].key == key) {
                pos_out = idx;
                return true;
            }
            if (slot_[idx].state == State::Deleted && first_deleted < 0) first_deleted = idx;
            if (slot_[idx].state == State::Empty) {
                pos_out = (first_deleted >= 0 ? first_deleted : idx);
                return true;
            }
        }
        pos_out = first_deleted;
        return first_deleted >= 0;
    }

    /*
     * 功能：收集当前所有 Occupied 的 key（用于 ASL 计算）
     */
    std::vector<long long> occupied_keys() const {
        std::vector<long long> keys;
        keys.reserve(static_cast<size_t>(size_));
        for (int i = 0; i < m_; ++i) {
            if (slot_[i].state == State::Occupied) keys.push_back(slot_[i].key);
        }
        return keys;
    }

    int m_ = 0;
    ProbeType type_ = ProbeType::Linear;
    int second_mod_ = 0;
    std::vector<Slot> slot_;
    int size_ = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int m = 0, n = 0, q = 0;
    std::string probe;
    int second_mod = 0;
    if (!(std::cin >> m >> probe >> second_mod >> n)) return 0;

    ProbeType type = parse_probe_type(probe);
    OpenAddressHashSet set(m, type, second_mod);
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
            int probes = 0;
            bool ok = set.contains(x, &probes);
            std::cout << (ok ? "YES " : "NO ") << probes << "\n";
        } else if (op == "print") {
            set.print_table();
        } else if (op == "asl_success") {
            std::cout << set.asl_success() << "\n";
        } else if (op == "asl_unsuccess") {
            double v = set.asl_unsuccess_by_start_index();
            if (v < 0) std::cout << "ERROR\n";
            else std::cout << v << "\n";
        } else if (op == "size") {
            std::cout << set.size() << "\n";
        } else {
            std::cout << "ERROR\n";
        }
    }
    return 0;
}
