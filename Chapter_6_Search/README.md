# 第 6 章：搜索

本章讨论在静态与动态数据集合上实现高效搜索。核心评价指标为平均搜索长度（ASL），并围绕“基于比较”的结构从线性/折半搜索过渡到 BST、AVL、伸展树与红黑树等动态搜索树，同时给出最优二叉搜索树（OBST）的动态规划求解。

## 1. 知识体系概述

- 静态搜索：顺序查找、折半查找；重点是成功/不成功 ASL 的计算
- 动态搜索：BST 的插入删除与退化；用 AVL/红黑树保持 \(O(\log n)\)；伸展树利用局部性优化均摊性能
- 最优二叉搜索树：给定成功/失败查找概率，用 DP 使期望代价最小

## 2. 代码文件索引表

| 文件 | 内容 | 关键点 |
|---|---|---|
| `linear_and_binary_search.cpp` | 线性搜索与折半搜索（含 ASL 计算） | 比较次数统计、成功/失败 ASL |
| `binary_search_tree_dynamic.cpp` | BST 动态插入删除、查找与 ASL | 退化、IPL/EPL 与 ASL |
| `avl_tree_dynamic.cpp` | AVL 树插入删除、查找与高度 | LL/RR/LR/RL 旋转 |
| `splay_tree_dynamic.cpp` | 伸展树插入删除、查找（访问后伸展） | Zig/Zig-Zig/Zig-Zag |
| `red_black_tree_insert.cpp` | 红黑树插入与查找 | 变色与旋转、黑高 |
| `optimal_bst_dp.cpp` | OBST 动态规划（Knuth 优化） | 期望代价最小化 |

## 3. 典型测试用例（含预期输出）

### 3.1 `binary_search_tree_dynamic.cpp`

输入：
```text
9
insert 5
insert 2
insert 8
insert 1
insert 3
inorder
asl
erase 2
inorder
```

预期输出（示例）：
```text
YES
YES
YES
YES
YES
1 2 3 5 8
2.200000 2.000000
YES
1 3 5 8
```

