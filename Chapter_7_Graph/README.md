# 第 7 章：图

本章讨论图（Graph）的存储表示、遍历（DFS/BFS）以及三类核心算法：最小生成树、最短路径与活动网络（AOV/AOE）。

## 1. 知识体系概述

### 1.1 图的基本概念

- 图 \(G=(V,E)\)：顶点集合 \(V\) 与边集合 \(E\)
- 有向图/无向图：边是否带方向
- 连通性：无向图的连通分量；有向图的可达性

### 1.2 存储结构

- 邻接矩阵：空间 \(O(n^2)\)，适合稠密图，判边 \(O(1)\)
- 邻接表：空间 \(O(n+m)\)，适合稀疏图

### 1.3 遍历

- DFS：递归/栈；常用于连通性、生成树、拓扑相关问题
- BFS：队列；按层推进，常用于最短路（无权图）

### 1.4 三大经典算法

- MST：Prim（稠密图）、Kruskal（稀疏图 + 并查集）
- 最短路径：Dijkstra（非负权单源）、Floyd（全源）
- 活动网络：
  - AOV：拓扑排序（有环则无拓扑序）
  - AOE：关键路径（计算 Ve/Vl、e/l，找关键活动）

## 2. 代码文件索引表

| 文件 | 内容 | 关键点 |
|---|---|---|
| `graph_traversal_dfs_bfs.cpp` | DFS/BFS 遍历森林 | 邻接表 + 升序访问 |
| `mst_prim.cpp` | Prim 最小生成树 | 邻接矩阵 \(O(n^2)\) |
| `mst_kruskal.cpp` | Kruskal 最小生成树 | 排序 + 并查集判环 |
| `shortest_path_dijkstra.cpp` | Dijkstra 单源最短路 | 非负权 + 堆 |
| `shortest_path_floyd.cpp` | Floyd 全源最短路 | \(O(n^3)\) + 负环检测 |
| `topological_sort_aov.cpp` | AOV 拓扑排序 | Kahn + 小根堆 |
| `critical_path_aoe.cpp` | AOE 关键路径 | Ve/Vl + 关键活动 e==l |

## 3. 复杂度分析（核心结论）

- 邻接矩阵：空间 \(O(n^2)\)
- 邻接表：空间 \(O(n+m)\)
- DFS/BFS：时间 \(O(n+m)\)
- Prim（矩阵版）：时间 \(O(n^2)\)
- Kruskal：时间 \(O(m\log m)\)
- Dijkstra（堆版）：时间 \(O((n+m)\log n)\)
- Floyd：时间 \(O(n^3)\)
- 拓扑排序：时间 \(O(n+m)\)
- 关键路径：时间 \(O(n+m)\)

## 4. 典型测试用例（含预期输出）

### 4.1 `topological_sort_aov.cpp`

输入：
```text
6 6
1 2
1 3
2 4
3 4
4 5
4 6
```

预期输出（示例）：
```text
1 2 3 4 5 6
```

### 4.2 `mst_kruskal.cpp`

输入：
```text
4 5
1 2 1
1 3 4
2 3 2
2 4 7
3 4 3
```

预期输出（示例）：
```text
6
1 2 1
2 3 2
3 4 3
```

