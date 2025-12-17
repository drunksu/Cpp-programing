/*
 * 文件名：circular_linked_list_josephus.cpp
 * 功能：循环单链表的典型应用——约瑟夫问题（Josephus）
 *
 * 问题描述：
 *   n 个人围成一圈，从编号 s 开始报数，每报到 m 的人出列，直到剩下最后一个人。
 *
 * 输入格式：
 *   n m s
 *   其中 n>=1, m>=1, 1<=s<=n
 *
 * 输出格式：
 *   输出 n 个整数，按“出列顺序”依次输出（最后一个输出的是最终幸存者）。
 *   数字之间用空格分隔，行末换行。
 */

#include <iostream>

struct Node {
    int id = 0;
    Node* next = nullptr;
};

/*
 * 功能：建立包含 1..n 的循环单链表
 * 参数：
 *   n：结点个数
 * 返回值：循环链表的首结点指针（即编号为 1 的结点）
 */
static Node* build_circular_list(int n) {
    Node* head = nullptr;
    Node* tail = nullptr;
    for (int i = 1; i <= n; ++i) {
        Node* node = new Node();
        node->id = i;
        node->next = nullptr;
        if (!head) {
            head = node;
            tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }
    tail->next = head;
    return head;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0, m = 0, s = 0;
    if (!(std::cin >> n >> m >> s)) {
        return 0;
    }
    if (n <= 0 || m <= 0 || s < 1 || s > n) {
        return 0;
    }

    Node* head = build_circular_list(n);

    /*
     * 关键步骤：
     *   为了能在单链表中 O(1) 删除当前结点，需要同时维护当前结点 cur
     *   以及它的前驱结点 prev（prev->next == cur）。
     */
    Node* prev = head;
    while (prev->next != head) {
        prev = prev->next;
    }

    Node* cur = head;
    for (int i = 1; i < s; ++i) {
        prev = cur;
        cur = cur->next;
    }

    bool first_out = true;
    int remaining = n;
    while (remaining > 0) {
        for (int step = 1; step < m; ++step) {
            prev = cur;
            cur = cur->next;
        }

        if (!first_out) std::cout << ' ';
        first_out = false;
        std::cout << cur->id;

        Node* to_delete = cur;
        prev->next = cur->next;
        cur = cur->next;
        if (to_delete == head) {
            head = cur;
        }
        delete to_delete;
        --remaining;
    }
    std::cout << "\n";

    return 0;
}
