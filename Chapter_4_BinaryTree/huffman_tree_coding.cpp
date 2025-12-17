#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

struct HuffNode {
    long long weight = 0;
    char symbol = 0;
    char min_symbol = 0;
    int id = 0;
    HuffNode* left = nullptr;
    HuffNode* right = nullptr;
};

struct NodeCmp {
    bool operator()(const HuffNode* a, const HuffNode* b) const {
        if (a->weight != b->weight) return a->weight > b->weight;
        if (a->min_symbol != b->min_symbol) return a->min_symbol > b->min_symbol;
        return a->id > b->id;
    }
};

static void destroy(HuffNode* root) {
    if (!root) return;
    destroy(root->left);
    destroy(root->right);
    delete root;
}

static void build_codes(HuffNode* root, std::string& path, std::unordered_map<char, std::string>& codes) {
    if (!root) return;
    if (!root->left && !root->right) {
        if (path.empty()) path = "0";
        codes[root->symbol] = path;
        if (path == "0") path.clear();
        return;
    }
    path.push_back('0');
    build_codes(root->left, path, codes);
    path.back() = '1';
    build_codes(root->right, path, codes);
    path.pop_back();
}

static bool is_bit_string(const std::string& s) {
    for (char c : s) {
        if (c != '0' && c != '1') return false;
    }
    return true;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) return 0;
    if (n <= 0) return 0;

    std::vector<char> symbols;
    symbols.reserve(static_cast<size_t>(n));
    std::vector<long long> weights;
    weights.reserve(static_cast<size_t>(n));

    for (int i = 0; i < n; ++i) {
        char c = 0;
        long long w = 0;
        std::cin >> c >> w;
        symbols.push_back(c);
        weights.push_back(w);
    }

    std::priority_queue<HuffNode*, std::vector<HuffNode*>, NodeCmp> pq;
    int next_id = 1;
    for (int i = 0; i < n; ++i) {
        HuffNode* node = new HuffNode();
        node->weight = weights[i];
        node->symbol = symbols[i];
        node->min_symbol = symbols[i];
        node->id = next_id++;
        pq.push(node);
    }

    if (pq.empty()) return 0;

    while (pq.size() > 1) {
        HuffNode* a = pq.top();
        pq.pop();
        HuffNode* b = pq.top();
        pq.pop();

        HuffNode* p = new HuffNode();
        p->weight = a->weight + b->weight;
        p->symbol = 0;
        p->min_symbol = (a->min_symbol < b->min_symbol ? a->min_symbol : b->min_symbol);
        p->id = next_id++;
        p->left = a;
        p->right = b;
        pq.push(p);
    }

    HuffNode* root = pq.top();
    std::unordered_map<char, std::string> codes;
    codes.reserve(static_cast<size_t>(n) * 2);
    std::string path;
    build_codes(root, path, codes);

    long long wpl = 0;
    for (int i = 0; i < n; ++i) {
        const std::string& code = codes[symbols[i]];
        wpl += weights[i] * static_cast<long long>(code.size());
    }

    int q = 0;
    if (!(std::cin >> q)) {
        std::cout << wpl << "\n";
        for (int i = 0; i < n; ++i) {
            std::cout << symbols[i] << " " << codes[symbols[i]] << "\n";
        }
        destroy(root);
        return 0;
    }

    for (int i = 0; i < q; ++i) {
        std::string op;
        std::cin >> op;
        if (op == "wpl") {
            std::cout << wpl << "\n";
        } else if (op == "codes") {
            for (int j = 0; j < n; ++j) {
                std::cout << symbols[j] << " " << codes[symbols[j]] << "\n";
            }
        } else if (op == "encode") {
            std::string s;
            std::cin >> s;
            std::string out;
            bool ok = true;
            for (char c : s) {
                auto it = codes.find(c);
                if (it == codes.end()) {
                    ok = false;
                    break;
                }
                out += it->second;
            }
            if (!ok) std::cout << "ERROR\n";
            else std::cout << out << "\n";
        } else if (op == "decode") {
            std::string bits;
            std::cin >> bits;
            if (!is_bit_string(bits)) {
                std::cout << "ERROR\n";
                continue;
            }
            if (!root->left && !root->right) {
                bool ok = true;
                for (char b : bits) {
                    if (b != '0') {
                        ok = false;
                        break;
                    }
                }
                if (!ok) {
                    std::cout << "ERROR\n";
                } else {
                    std::string out(bits.size(), root->symbol);
                    std::cout << out << "\n";
                }
                continue;
            }
            std::string out;
            HuffNode* cur = root;
            bool ok = true;
            for (char b : bits) {
                if (!cur) {
                    ok = false;
                    break;
                }
                cur = (b == '0' ? cur->left : cur->right);
                if (!cur) {
                    ok = false;
                    break;
                }
                if (!cur->left && !cur->right) {
                    out.push_back(cur->symbol);
                    cur = root;
                }
            }
            if (!ok || cur != root) std::cout << "ERROR\n";
            else std::cout << out << "\n";
        } else {
            std::cout << "ERROR\n";
        }
    }

    destroy(root);
    return 0;
}

