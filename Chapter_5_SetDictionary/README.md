# 第 5 章：集合与字典

本章关注数据元素之间的“隶属关系”与“按关键码检索”，核心实现手段是并查集（处理不相交集合）与散列（Hashing）（实现接近 \(O(1)\) 的查找）。

## 1. 知识体系概述

### 1.1 集合与字典

- 集合（Set）：元素互不相同，关注成员关系（是否存在）
- 字典（Dictionary）：以关键码（Key）定位数据项，支持插入、删除、查找、修改

### 1.2 并查集（Union-Find / DSU）

关键操作：

- `Find(x)`：查找元素所属集合的代表（根）
- `Union(a,b)`：合并两个集合

两个高频优化：

- 路径压缩：将访问路径上的结点直接挂到根上
- 按规模/按秩合并：小树挂大树，避免退化

### 1.3 散列（Hash）

散列表 = 散列函数 + 冲突处理策略。

- 散列函数：除留余数法等，将 Key 映射到 \([0, m-1]\)
- 冲突解决：
  - 开放定址（闭散列）：线性探查、二次探查、双散列
  - 拉链法（开散列）：同槽位元素用链表/向量串起来

装填因子：\(\alpha = \frac{n}{m}\)。\(\alpha\) 越大，冲突越多，ASL 越大。

## 2. 代码文件索引表

| 文件 | 内容 | 关键点 |
|---|---|---|
| `disjoint_set_union_find.cpp` | 并查集（路径压缩 + 按规模合并） | 动态连通性、等价类 |
| `hash_table_open_addressing.cpp` | 开放定址散列表（linear/quadratic/double） | 探查序列与冲突处理 |
| `hash_table_separate_chaining.cpp` | 拉链法散列表（Set） | 冲突集中在桶内 |
| `dictionary_string_int.cpp` | 字典（string->int，拉链法哈希表） | put/get/erase |

## 3. 复杂度分析（核心结论）

- 并查集：均摊接近 \(O(1)\)（严格为 \(O(\alpha(n))\)）
- 开放定址：平均查找与 \(\alpha\) 强相关，\(\alpha\) 越大越慢
- 拉链法：平均每个桶长度约为 \(\alpha\)，查找平均比较次数随之增长

## 4. 典型测试用例（含预期输出）

### 4.1 `disjoint_set_union_find.cpp`

输入：
```text
5 7
union 1 2
union 2 3
same 1 3
same 1 4
size 2
count
find 3
```

预期输出：
```text
YES
YES
YES
NO
3
3
1
```

### 4.2 `hash_table_separate_chaining.cpp`

输入：
```text
5 6
10 15 20 7 12 17
5
find 7
find 8
asl_success
asl_unsuccess
size
```

预期输出（示例）：
```text
YES 1
NO 2
1.33333
1.2
6
```

