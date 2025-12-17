/*
 * 文件名：dictionary_string_int.cpp
 * 功能：字典（Dictionary）—— key 为字符串、value 为整数的哈希表实现（拉链法）
 *
 * 说明：
 *   - 本文件实现 map-like 的基本操作：put/get/erase/contains/size
 *   - 散列函数使用 FNV-1a（简单、分布较均匀），并对 m 取模得到桶下标
 *   - 冲突处理采用拉链法：每个桶用 vector 存放 (key,value) 对
 *
 * 输入格式：
 *   m q
 *   接下来 q 行操作：
 *     put key value     插入或更新（NEW/UPDATE）
 *     get key           查询（输出 value 或 NOT_FOUND）
 *     erase key         删除（YES/NO）
 *     contains key      是否存在（YES/NO）
 *     size              当前键值对数量
 *
 * 输出格式：
 *   按操作要求输出。
 */

#include <iostream>
#include <string>
#include <utility>
#include <vector>

/*
 * 功能：FNV-1a 字符串散列
 */
static unsigned long long hash_string(const std::string& s) {
    unsigned long long h = 1469598103934665603ULL;
    for (unsigned char c : s) {
        h ^= static_cast<unsigned long long>(c);
        h *= 1099511628211ULL;
    }
    return h;
}

class Dictionary {
public:
    /*
     * 功能：初始化 m 个桶
     */
    explicit Dictionary(int m) : m_(m) {
        bucket_.assign(static_cast<size_t>(m_), std::vector<std::pair<std::string, long long>>());
    }

    /*
     * 功能：插入或更新
     * 返回值：插入新 key 返回 true；更新旧 key 返回 false
     */
    bool put(const std::string& key, long long value) {
        int idx = static_cast<int>(hash_string(key) % static_cast<unsigned long long>(m_));
        auto& b = bucket_[idx];
        for (auto& kv : b) {
            if (kv.first == key) {
                kv.second = value;
                return false;
            }
        }
        b.push_back({key, value});
        ++size_;
        return true;
    }

    /*
     * 功能：按 key 查询
     * 返回值：存在返回 true 并写出 out；不存在返回 false
     */
    bool get(const std::string& key, long long& out) const {
        int idx = static_cast<int>(hash_string(key) % static_cast<unsigned long long>(m_));
        const auto& b = bucket_[idx];
        for (const auto& kv : b) {
            if (kv.first == key) {
                out = kv.second;
                return true;
            }
        }
        return false;
    }

    /*
     * 功能：删除 key
     */
    bool erase(const std::string& key) {
        int idx = static_cast<int>(hash_string(key) % static_cast<unsigned long long>(m_));
        auto& b = bucket_[idx];
        for (size_t i = 0; i < b.size(); ++i) {
            if (b[i].first == key) {
                b[i] = b.back();
                b.pop_back();
                --size_;
                return true;
            }
        }
        return false;
    }

    /*
     * 功能：是否包含 key
     */
    bool contains(const std::string& key) const {
        long long v = 0;
        return get(key, v);
    }

    /*
     * 功能：当前键值对数量
     */
    int size() const { return size_; }

private:
    int m_ = 0;
    std::vector<std::vector<std::pair<std::string, long long>>> bucket_;
    int size_ = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int m = 0, q = 0;
    if (!(std::cin >> m >> q)) return 0;
    if (m <= 0) return 0;

    Dictionary dict(m);
    for (int i = 0; i < q; ++i) {
        std::string op;
        std::cin >> op;
        if (op == "put") {
            std::string key;
            long long val = 0;
            std::cin >> key >> val;
            std::cout << (dict.put(key, val) ? "NEW\n" : "UPDATE\n");
        } else if (op == "get") {
            std::string key;
            std::cin >> key;
            long long val = 0;
            if (!dict.get(key, val)) std::cout << "NOT_FOUND\n";
            else std::cout << val << "\n";
        } else if (op == "erase") {
            std::string key;
            std::cin >> key;
            std::cout << (dict.erase(key) ? "YES\n" : "NO\n");
        } else if (op == "contains") {
            std::string key;
            std::cin >> key;
            std::cout << (dict.contains(key) ? "YES\n" : "NO\n");
        } else if (op == "size") {
            std::cout << dict.size() << "\n";
        } else {
            std::cout << "ERROR\n";
        }
    }
    return 0;
}
