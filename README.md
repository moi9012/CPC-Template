# CPC-Template

> A collection of C++ templates for competitive programming.

一个面向 ACM/ICPC、CCPC 等算法竞赛的 C++ 模板仓库，收录常用数据结构、图论、数学、字符串及其他算法模板，旨在提供一套方便查阅、复用和维护的竞赛代码库。

## 📂 Directory Structure

| Directory | Description |
|:--|:--|
| `00-Base` | 基础代码、综合竞赛模板 |
| `01-Data-Structure` | 常用数据结构 |
| `02-Tree` | 树上算法与树结构 |
| `03-Graph-Theory` | 图论、最短路、网络流 |
| `04-DP` | 动态规划相关模板 |
| `05-Mathematics` | 数论、线性代数、生成函数与数值计算 |
| `06-String` | 字符串算法 |
| `07-Game-Theory` | 博弈论与 SG 函数 |
| `08-Tools` | 数据生成与辅助工具 |
| `docs` | 算法笔记与补充文档 |

## 📚 Template Index

### 00. Base

| Template | Description |
|:--|:--|
| `CPC_Template_Enhanced.cpp` | 综合竞赛模板，整合常用头文件、宏定义及基础代码 |
| `K_base.cpp` | 基础代码模板 |

### 01. Data Structure

| Template | Description |
|:--|:--|
| `BIT.cpp` | 树状数组，支持单点修改、前缀和及区间查询 |
| `Block.cpp` | 分块数据结构，支持区间维护 |
| `DSU.cpp` | 并查集，维护集合合并与连通性 |
| `ST.cpp` | Sparse Table，支持静态区间最值查询 |
| `Segment_Tree.cpp` | 线段树，支持区间查询与修改 |
| `trie.cpp` | Trie 字典树，支持高效前缀检索 |

### 02. Tree

| Template | Description |
|:--|:--|
| `LCA.cpp` | 最近公共祖先（LCA） |
| `tree_chain.cpp` | 树链剖分，支持树上路径与子树操作 |

### 03. Graph Theory

| Template | Description |
|:--|:--|
| `dijkstra.cpp` | Dijkstra 最短路算法 |
| `dinic.cpp` | Dinic 最大流算法 |
| `mcmf.cpp` | 最小费用最大流 |
| `tarjan.cpp` | Tarjan 算法，处理强连通分量等图论问题 |

### 04. DP

| Template | Description |
|:--|:--|
| `digitDP.cpp` | 数位 DP，处理数位约束与区间计数问题 |

### 05. Mathematics

| Template | Description |
|:--|:--|
| `Euc.cpp` | 欧几里得算法及相关扩展 |
| `Guass.cpp` | 高斯消元 |
| `Lag.cpp` | 拉格朗日插值 |
| `NTT(GenF).cpp` | 数论变换与生成函数 |
| `Simpson.cpp` | Simpson 数值积分 |
| `fwt.cpp` | 快速沃尔什变换（FWT） |
| `ksm_inv.cpp` | 快速幂与乘法逆元 |
| `matrix.cpp` | 矩阵运算与矩阵快速幂 |
| `phi_mobius.cpp` | 欧拉函数与莫比乌斯函数 |
| `sieve.cpp` | 数论筛法 |

### 06. String

| Template | Description |
|:--|:--|
| `String.cpp` | 字符串相关算法模板 |

### 07. Game Theory

| Template | Description |
|:--|:--|
| `SG.cpp` | SG 函数与组合游戏相关算法 |

### 08. Tools

| Template | Description |
|:--|:--|
| `GenData.cpp` | 随机数据生成工具，可用于构造测试数据与程序对拍 |

## 🛠️ Usage

大部分模板采用 C++ 实现，可以根据具体题目需求复制或整合到自己的代码中。

推荐使用 C++17 或更高版本。

```bash
g++ -std=c++17 -O2 -pipe -static -s main.cpp -o main
```

部分模板可能依赖综合模板中的类型别名、宏定义或其他基础代码，使用前请检查对应文件的依赖关系。

## 📝 Notes

- 模板持续整理与更新。
- 部分算法会根据竞赛需求提供不同实现。
- 欢迎提出 Issue 或 Pull Request，共同完善模板库。

---

**For Competitive Programming.**
