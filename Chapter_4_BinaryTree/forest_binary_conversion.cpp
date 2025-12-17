#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

struct PairChar {
    char left = '#';
    char right = '#';
};

static bool read_char_or_hash(char& out) {
    std::string s;
    if (!(std::cin >> s)) return false;
    if (s == "#") out = '#';
    else out = s[0];
    return true;
}

static void print_char_or_hash(char c) {
    if (c == '#') std::cout << "#";
    else std::cout << c;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string mode;
    if (!(std::cin >> mode)) return 0;

    if (mode == "forest_to_binary") {
        int n = 0;
        std::cin >> n;
        if (n <= 0) {
            std::cout << "ROOT #\n0\n";
            return 0;
        }

        std::vector<char> labels(static_cast<size_t>(n));
        std::unordered_map<char, int> pos;
        pos.reserve(static_cast<size_t>(n) * 2);

        for (int i = 0; i < n; ++i) {
            std::string s;
            std::cin >> s;
            char c = s[0];
            labels[i] = c;
            pos[c] = i;
        }

        std::vector<std::vector<char>> children(static_cast<size_t>(n));
        std::vector<int> indeg(static_cast<size_t>(n), 0);

        for (int i = 0; i < n; ++i) {
            int k = 0;
            std::cin >> k;
            children[i].reserve(static_cast<size_t>(k));
            for (int j = 0; j < k; ++j) {
                std::string s;
                std::cin >> s;
                char ch = s[0];
                children[i].push_back(ch);
                auto it = pos.find(ch);
                if (it != pos.end()) indeg[it->second]++;
            }
        }

        std::vector<char> roots;
        for (int i = 0; i < n; ++i) {
            if (indeg[i] == 0) roots.push_back(labels[i]);
        }

        std::vector<PairChar> lr(static_cast<size_t>(n));
        for (int i = 0; i < n; ++i) {
            if (!children[i].empty()) {
                lr[i].left = children[i][0];
                for (size_t j = 0; j + 1 < children[i].size(); ++j) {
                    char a = children[i][j];
                    char b = children[i][j + 1];
                    if (pos.count(a)) lr[pos[a]].right = b;
                }
            }
        }

        for (size_t j = 0; j + 1 < roots.size(); ++j) {
            char a = roots[j];
            char b = roots[j + 1];
            lr[pos[a]].right = b;
        }

        std::cout << "ROOT ";
        if (roots.empty()) std::cout << "#\n";
        else std::cout << roots[0] << "\n";

        std::cout << n << "\n";
        for (int i = 0; i < n; ++i) {
            std::cout << labels[i] << " ";
            print_char_or_hash(lr[i].left);
            std::cout << " ";
            print_char_or_hash(lr[i].right);
            std::cout << "\n";
        }
        return 0;
    }

    if (mode == "binary_to_forest") {
        std::string root_token;
        std::cin >> root_token;
        char root_label = '#';
        if (root_token == "ROOT") {
            read_char_or_hash(root_label);
        } else if (root_token == "#") {
            root_label = '#';
        } else {
            root_label = root_token[0];
        }
        int n = 0;
        std::cin >> n;
        if (n <= 0 || root_label == '#') {
            std::cout << "0\n\n";
            return 0;
        }

        std::vector<char> labels(static_cast<size_t>(n));
        std::vector<PairChar> lr(static_cast<size_t>(n));
        std::unordered_map<char, int> pos;
        pos.reserve(static_cast<size_t>(n) * 2);

        for (int i = 0; i < n; ++i) {
            std::string s;
            std::cin >> s;
            labels[i] = s[0];
            char l = '#', r = '#';
            read_char_or_hash(l);
            read_char_or_hash(r);
            lr[i].left = l;
            lr[i].right = r;
            pos[labels[i]] = i;
        }

        std::vector<char> roots;
        char cur = root_label;
        while (cur != '#') {
            roots.push_back(cur);
            auto it = pos.find(cur);
            if (it == pos.end()) break;
            cur = lr[it->second].right;
        }

        std::vector<std::vector<char>> children(static_cast<size_t>(n));
        for (int i = 0; i < n; ++i) {
            char c = labels[i];
            char child = lr[i].left;
            while (child != '#') {
                children[i].push_back(child);
                auto it = pos.find(child);
                if (it == pos.end()) break;
                child = lr[it->second].right;
            }
        }

        std::cout << roots.size() << "\n";
        for (size_t i = 0; i < roots.size(); ++i) {
            if (i) std::cout << ' ';
            std::cout << roots[i];
        }
        std::cout << "\n";

        for (int i = 0; i < n; ++i) {
            std::cout << labels[i] << " " << children[i].size();
            for (char ch : children[i]) std::cout << " " << ch;
            std::cout << "\n";
        }
        return 0;
    }

    return 0;
}
