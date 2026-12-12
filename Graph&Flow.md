# 图论 · 网络流专题

从**最短路**到**网络流**再到**二分图匹配**，这三块看起来是三套独立模板，实际上是同一套思想在不同约束下的特化。本专题的主线是：

> **松弛（Relaxation）解决"最优化值"，增广（Augmentation）解决"可行流"，而最小费用流是两者的合体。**

搞清楚这三个操作的边界，比背十个模板有用。

## 目录

- [一、三个核心操作的辨析](#一三个核心操作的辨析)
  - [1.1 松弛 Relaxation](#11-松弛-relaxation)
  - [1.2 增广 Augmentation](#12-增广-augmentation)
  - [1.3 松弛 vs 增广](#13-松弛-vs-增广)
- [二、Bellman-Ford](#二bellman-ford)
- [三、SPFA：Bellman-Ford 的队列优化](#三spfabellman-ford-的队列优化)
- [四、最大流](#四最大流)
  - [4.1 残量网络与增广路](#41-残量网络与增广路)
  - [4.2 EK：朴素的增广路做法](#42-ek朴素的增广路做法)
  - [4.3 Dinic：分层 + 多路增广](#43-dinic分层--多路增广)
- [五、最小费用最大流 MCMF](#五最小费用最大流-mcmf)
  - [5.1 SPFA 版](#51-spfa-版)
  - [5.2 Dijkstra + 势函数版](#52-dijkstra--势函数版)
- [六、二分图匹配](#六二分图匹配)
  - [6.1 二分图的增广路：Berge 引理](#61-二分图的增广路berge-引理)
  - [6.2 匈牙利算法](#62-匈牙利算法)
  - [6.3 Hopcroft-Karp](#63-hopcroft-karp)
  - [6.4 二分图增广路 = 单位容量残量网络的增广路](#64-二分图增广路--单位容量残量网络的增广路)
  - [6.5 KM 带权匹配](#65-km-带权匹配)
- [七、选型速查表](#七选型速查表)
- [八、常见挂点](#八常见挂点)

---

## 一、三个核心操作的辨析

### 1.1 松弛 Relaxation

**所属领域**：最短路（Bellman-Ford / SPFA / Dijkstra）

**动作**：用一条边去尝试改进终点的距离估计值。

```
if (dis[u] + w(u,v) < dis[v])
    dis[v] = dis[u] + w(u,v);
```

**本质特征**：

- **只更新一个标量**（`dis[v]`），不修改图本身。图的边权、结构全程不变
- **单调不可逆**：`dis[v]` 只会越来越小，一旦被更新就不会回退。这是最短路问题"无后效性"的体现
- **无需记录路径**：求值不需要知道路怎么走。需要路径时才额外维护 `pre[v] = u`
- **终止条件**：一整轮扫描没有任何边能松弛成功 → 所有 `dis` 已收敛

**一句话**：松弛是"**用局部信息改进全局估计**"，改的是**数值**。

### 1.2 增广 Augmentation

**所属领域**：网络流（Ford-Fulkerson / EK / Dinic / MCMF）

**动作**：在残量网络里找一条从源点 S 到汇点 T 的路径 P，沿 P 推送尽可能多的流量。

```
1. 找一条 S → T 的路径 P，路径上每条边剩余容量 > 0
2. 瓶颈 f = min{ 路径上每条边的剩余容量 }
3. 沿 P 更新：
     正向边 cap -= f
     反向边 cap += f      ← 这一步是灵魂
4. flow += f
```

**本质特征**：

- **修改图本身**：边上的剩余容量被真实改变了，下一轮增广面对的是一个新图（残量网络）
- **可逆**：反向边 `cap += f` 提供了"**退流通道**"。后续增广路如果走了某条边的反向边，等价于把之前推过去的流量撤回一部分、重新规划。这就是为什么朴素贪心不会漏掉最优解
- **一次改一整条路径**，不是一个点
- **推送量由瓶颈决定**：`f = min(剩余容量)`，可能 > 1，也可能 = 1
- **终止条件**：残量网络中不存在 S→T 的路径。此时由**最大流最小割定理**，当前流即最大流

**一句话**：增广是"**沿可行路径推进一个解，并保留反悔余地**"，改的是**状态**。

### 1.3 松弛 vs 增广

| | 松弛 Relaxation | 增广 Augmentation |
|---|---|---|
| 所属 | 最短路 | 网络流 |
| 作用对象 | 单个 `dis[v]` | 一整条 S→T 路径 |
| 修改什么 | 距离估计值（图的副本信息） | 边的剩余容量（图本身） |
| 修改量 | 无"量"的概念 | 瓶颈容量 `f = min cap` |
| 可逆性 | **不可逆**，单调下降 | **可逆**，靠反向边退流 |
| 是否需要路径 | 求值不需要 | **必须**沿路径操作 |
| 累计目标 | 每个点的最优距离 | 总流量 / 总费用 |
| 终止判据 | 无边可松弛 | 无增广路（= 最小割） |
| 反向边 | 不存在这个概念 | **核心机制** |

**关键区别**：最短路是"**求值问题**"，网络流是"**构造解问题**"。前者只要知道最短是多少，后者必须真的把流推过去，而且要允许推错了再撤回来。反向边就是这个"撤回权"。

**MCMF 把两者缝在了一起**：

```
while (存在费用更小的增广路):
    ① 用 SPFA / Dijkstra 在残量网络上【松弛】，求出 S 到各点的最小费用
       同时记录 preV[] / preE[] 前驱，还原出这条最短路
    ② 沿这条路【增广】：取瓶颈容量 f，正向边减 f，反向边加 f
    ③ flow += f, cost += f * dis[T]
```

每一轮 = **松弛找路 + 增广推流**。这就是 SSP（Successive Shortest Path，逐次最短路）算法。理解了这个循环，MCMF 的代码就只是把 SPFA 和 EK 拼起来。

---

## 二、Bellman-Ford

> 只说明，不给代码——它的价值在于**理解 SPFA 为什么能优化**，实战中几乎总是用 SPFA 或 Dijkstra 替代。

### 解决的问题

**单源最短路**，且满足两个 Dijkstra 做不到的条件：

1. **允许负权边**
2. **能检测负权环**（负环存在时最短路无定义，Bellman-Ford 能报告出来）

典型用途：
- 有负权边的图求最短路
- 判负环（差分约束系统判无解、货币套利检测）
- **为 MCMF 计算初始势函数** `h[]`（见 [5.2](#52-dijkstra--势函数版)）

### 做法

一句话：**把所有边松弛 n−1 轮。**

```
初始化：dis[s] = 0，其余 dis[v] = INF
重复 n-1 次：
    遍历图中每一条边 (u, v, w)：
        if (dis[u] + w < dis[v]) dis[v] = dis[u] + w
第 n 次再遍历一遍所有边：
    若仍有边能松弛成功 → 图中存在从 s 可达的负权环
```

**为什么是 n−1 轮**：一条最短路最多包含 n−1 条边。第 k 轮结束后，所有"边数 ≤ k"的最短路一定已经确定。所以 n−1 轮后全部收敛。

**为什么第 n 轮还能松弛就说明有负环**：如果不存在负环，n−1 轮必然收敛；第 n 轮还能改进，说明存在一条边数 ≥ n 的"更短路"，在 n 个点的图里这意味着路径上有重复点，即存在环，且该环权值为负。

### 复杂度

| | |
|---|---|
| 时间 | **O(V·E)** |
| 空间 | O(V) |

### 它的问题

每一轮都无差别地扫描**全部 E 条边**，但绝大多数边在该轮根本不可能被松弛——因为它们的起点 `dis[u]` 在这一轮压根没变化过。这就是 SPFA 要砍掉的浪费。

---

## 三、SPFA：Bellman-Ford 的队列优化

### 队列优化的核心观察

> **只有当 `dis[u]` 被更新时，`u` 的出边才有可能改进别的点。**

朴素 Bellman-Ford 每轮扫全部 E 条边，其中大量边的起点在本轮 `dis` 没变，扫了也是白扫。SPFA 的做法是：**只把"刚刚被更新过、出边还没重新检查"的点放进队列，只处理这些点。**

### 做法

```
1. dis[s] = 0，s 入队，inq[s] = true
2. 循环：
     u = 队首出队，inq[u] = false
     遍历 u 的所有出边 (u, v, w)：
         if (dis[u] + w < dis[v]):        ← 松弛
             dis[v] = dis[u] + w
             pre[v] = u                    ← 需要路径时记录
             if (!inq[v]):                 ← 关键：不在队列中才入队
                 v 入队，inq[v] = true
3. 队列空 → 结束
```

两个要点：

- **`inq[]` 数组防止重复入队**。同一个点在队列里出现两次是无意义的——它出队时总会用当时最新的 `dis` 去松弛出边，重复排队只会浪费时间
- **一个点可以被多次入队**（只要每次入队时它不在队列中）。`inq` 拦的是"同时存在两份"，不是"总共只能进一次"

### 代码

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 1LL << 60;

struct SPFA {
    int n;
    vector<vector<pair<int, ll>>> g;
    vector<ll> dis;
    vector<bool> inq;

    SPFA(int n) : n(n), g(n), dis(n), inq(n) {}

    void addEdge(int u, int v, ll w) { g[u].push_back({v, w}); }

    // 返回 false 表示存在从 s 可达的负环
    bool run(int s) {
        fill(dis.begin(), dis.end(), INF);
        fill(inq.begin(), inq.end(), false);
        vector<int> cnt(n, 0);
        queue<int> q;

        dis[s] = 0;
        q.push(s);
        inq[s] = true;

        while (!q.empty()) {
            int u = q.front(); q.pop();
            inq[u] = false;
            for (auto [v, w] : g[u]) {
                if (dis[u] + w < dis[v]) {
                    dis[v] = dis[u] + w;
                    if (!inq[v]) {
                        q.push(v);
                        inq[v] = true;
                        if (++cnt[v] >= n) return false;
                    }
                }
            }
        }
        return true;
    }
};
```

### 复杂度

| | |
|---|---|
| 平均 | **O(k·E)**，k 是常数，实测通常 2~3 |
| 最坏 | **O(V·E)**，退化成 Bellman-Ford |
| 空间 | O(V + E) |

**最坏情况是真实存在的**，网格图、菊花图、以及专门构造的"卡 SPFA"数据都能让它退化。竞赛里被卡 SPFA 是经典惨案。

### 判负环

上面代码用**入队次数**判据：`cnt[v] >= n` 说明 v 被反复更新了 n 次以上，存在负环。

另一种更稳的判据是**记录最短路经过的边数** `cnt[v] = cnt[u] + 1`，若 `cnt[v] >= n` 则有负环。这个判据不受"入队次数"的偶然波动影响，推荐在判负环题里用它。

### 什么时候该用 SPFA

| 场景 | 选择 |
|---|---|
| 边权全非负 | **Dijkstra**，别用 SPFA（会被卡） |
| 有负权边，求最短路 | SPFA |
| 判负环 | SPFA + 计数 |
| MCMF 求初始势函数 | SPFA（或 Bellman-Ford） |
| MCMF 每轮找费用最短路 | SPFA 版可用，稠密图建议 Dijkstra + 势函数 |

### 玄学优化（了解即可）

- **SLF（Small Label First）**：新点入队时，若 `dis[v] < dis[队首]`，插到队首而不是队尾。用 `deque` 实现。原理是让距离小的点先扩展，减少后续无用的松弛
- **LLL（Large Label Last）**：出队时若 `dis[u]` 大于当前队列中所有 `dis` 的平均值，把它扔回队尾，先处理更优的点

这两个都**不改变最坏复杂度**，但实测能快 20%~50%。正赛里不建议依赖。

---

## 四、最大流

### 4.1 残量网络与增广路

**网络流五要素**：有向图、源点 S、汇点 T、每条边容量 `cap(u,v)`、流量 `f(u,v)` 满足 `0 ≤ f ≤ cap` 且除 S/T 外流量守恒。

**残量网络（Residual Graph）**：对每条边同时维护两个方向

- 正向边：剩余容量 `cap - f`，表示"还能再推多少"
- **反向边**：剩余容量 `f`，表示"还能撤回多少"

反向边初始容量为 0，随着正向边被使用而增长。**它让算法能够推翻之前的决策**，这是 Ford-Fulkerson 方法正确性的根基。

**增广路**：残量网络中一条从 S 到 T、每条边剩余容量都 > 0 的路径。

### 4.2 EK：朴素的增广路做法

**Edmonds-Karp = Ford-Fulkerson + 用 BFS 找增广路**（保证每次找的是边数最少的增广路）。

```
while (BFS 能在残量网络中找到 S→T 的路径):
    f = 路径上的瓶颈容量
    沿路径更新正向边和反向边
    flow += f
```

复杂度 **O(V·E²)**。BFS 保证增广路长度单调不减，最多 O(VE) 次增广。

它和 SPFA 的结构高度相似（都是 BFS/队列 + 记录前驱 + 沿路回溯），差别只在：

| | SPFA / EK |
|---|---|
| 边可用的条件 | 边存在 | 剩余容量 > 0 |
| 优化的目标 | 距离和最小 | 边数最少（BFS） |
| 找到路径后做什么 | 记录答案 | **增广：推流量、改残量** |

EK 在 V ≤ 500、E ≤ 1e4 时够用，再大就换 Dinic。

### 4.3 Dinic：分层 + 多路增广

三个优化叠加：

1. **BFS 分层**：按"到 S 的边数"给每个点标 `level[]`，增广路只允许走 `level[v] == level[u] + 1` 的边。这样一次 BFS 后可以在分层图上做**多次** DFS 增广，而不是一条一条找
2. **DFS 多路增广**：一次 DFS 尽量把能推的流都推完（`while ((f = dfs(...)) > 0)`），而不是一次只推一条路
3. **当前弧优化 `it[]`**：记录每个点上次扫到第几条出边。已经确定推不动的边不必重复扫描

复杂度：一般图 **O(V²·E)**；**单位容量网络 O(E·√V)**；二分图匹配 O(E·√V)。

```cpp
struct Dinic {
    struct Edge { int to, rev; ll cap; };
    int n;
    vector<vector<Edge>> g;
    vector<int> level, it;

    Dinic(int n) : n(n), g(n), level(n), it(n) {}

    void addEdge(int u, int v, ll cap) {
        g[u].push_back({v, (int)g[v].size(), cap});
        g[v].push_back({u, (int)g[u].size() - 1, 0});
    }

    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (const auto &e : g[u])
                if (e.cap > 0 && level[e.to] == -1) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
        }
        return level[t] != -1;
    }

    ll dfs(int u, int t, ll f) {
        if (u == t) return f;
        for (int &i = it[u]; i < (int)g[u].size(); i++) {
            Edge &e = g[u][i];
            if (e.cap > 0 && level[e.to] == level[u] + 1) {
                ll d = dfs(e.to, t, min(f, e.cap));
                if (d > 0) {
                    e.cap -= d;
                    g[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }

    ll maxflow(int s, int t) {
        ll flow = 0, f;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            while ((f = dfs(s, t, INF)) > 0) flow += f;
        }
        return flow;
    }
};
```

`rev` 存的是反向边在**对方邻接表里的下标**，所以 `g[e.to][e.rev]` 直接拿到反向边。用 `vector` 存图时这个写法比链式前向星的 `i^1` 更直观。

---

## 五、最小费用最大流 MCMF

**目标**：在流量最大的前提下，总费用最小。每条边有 `cap`（容量）和 `cost`（单位流量费用）。

**算法族 SSP（逐次最短路）**：每一轮找一条**费用最小的增广路**，沿它增广。可以证明这样得到的就是最小费用最大流。

> 这里就是 [1.3](#13-松弛-vs-增广) 说的"松弛找路 + 增广推流"。

### 5.1 SPFA 版

残量网络里反向边的费用是 `-cost`（退流相当于把费用还回来），所以图中**一定有负权边**，必须用 SPFA 而不是 Dijkstra。

```cpp
struct MCMF {
    struct Edge { int to, rev, cap; ll cost; };
    int n;
    vector<vector<Edge>> g;
    vector<ll> dis;
    vector<int> preV, preE;
    vector<bool> inq;

    MCMF(int n) : n(n), g(n), dis(n), preV(n), preE(n), inq(n) {}

    void addEdge(int u, int v, int cap, ll cost) {
        g[u].push_back({v, (int)g[v].size(), cap, cost});
        g[v].push_back({u, (int)g[u].size() - 1, 0, -cost});
    }

    pair<ll, ll> run(int s, int t) {
        ll flow = 0, cost = 0;
        while (true) {
            // ---- ① 松弛：SPFA 求费用最短路 ----
            fill(dis.begin(), dis.end(), INF);
            fill(inq.begin(), inq.end(), false);
            dis[s] = 0;
            queue<int> q;
            q.push(s);
            inq[s] = true;
            while (!q.empty()) {
                int u = q.front(); q.pop();
                inq[u] = false;
                for (int i = 0; i < (int)g[u].size(); i++) {
                    const Edge &e = g[u][i];
                    if (e.cap > 0 && dis[u] + e.cost < dis[e.to]) {
                        dis[e.to] = dis[u] + e.cost;
                        preV[e.to] = u;
                        preE[e.to] = i;
                        if (!inq[e.to]) { q.push(e.to); inq[e.to] = true; }
                    }
                }
            }
            if (dis[t] == INF) break;

            // ---- ② 增广：沿 preV/preE 回溯推流 ----
            ll f = INF;
            for (int v = t; v != s; v = preV[v])
                f = min(f, (ll)g[preV[v]][preE[v]].cap);
            for (int v = t; v != s; v = preV[v]) {
                Edge &e = g[preV[v]][preE[v]];
                e.cap -= f;
                g[v][e.rev].cap += f;
            }
            flow += f;
            cost += f * dis[t];
        }
        return {flow, cost};
    }
};
```

复杂度 **O(f·V·E)**，f 是最大流值。流量大时会爆。

**求"最大费用最大流"**：把所有 `cost` 取负跑一遍，答案取负。

**求"最大权匹配"但不强制匹配满**：在 `if (dis[t] == INF) break;` 后面加一句 `if (dis[t] > 0) break;`——当最短路费用已经为正（求最大费用时取负后为正）时，再增广只会让总费用变差，提前停止。这个能力 KM 没有。

### 5.2 Dijkstra + 势函数版

SPFA 慢在有负权边。用 **Johnson 势函数** 把负权消掉：

给每个点一个势 `h[v]`，定义边 `(u,v)` 的**缩减费用**：

```
rc(u,v) = cost(u,v) + h[u] - h[v]
```

只要 `h` 满足 `h[v] ≤ h[u] + cost(u,v)`（即 `h` 是一组可行的最短路估计），就有 `rc ≥ 0`，可以跑 Dijkstra。

**维护方式**：每轮 Dijkstra 求出缩减费用意义下的 `dis[]` 后，令 `h[v] += dis[v]`，可以证明新的 `h` 仍然可行。

**初始 `h` 怎么来**（最容易挂的一步）：

- 若**原始图所有 cost ≥ 0**：`h` 全 0 即可，直接跑
- 若**原始图有负权边**：先用 **Bellman-Ford 或 SPFA 跑一遍**，令 `h[v] = dis[v]`，然后再进主循环

漏掉这一步，负权边会让第一轮 Dijkstra 直接算错，而且**不会报错，只会 WA**。

```cpp
struct MCMF_Dij {
    struct Edge { int to, rev, cap; ll cost; };
    int n;
    vector<vector<Edge>> g;
    vector<ll> dis, h;
    vector<int> preV, preE;

    MCMF_Dij(int n) : n(n), g(n), dis(n), h(n, 0), preV(n), preE(n) {}

    void addEdge(int u, int v, int cap, ll cost) {
        g[u].push_back({v, (int)g[v].size(), cap, cost});
        g[v].push_back({u, (int)g[u].size() - 1, 0, -cost});
    }

    // 原始图有负权边时，主循环前调用一次
    void initPotential(int s) {
        vector<bool> inq(n, false);
        fill(dis.begin(), dis.end(), INF);
        dis[s] = 0;
        queue<int> q;
        q.push(s);
        inq[s] = true;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            inq[u] = false;
            for (const auto &e : g[u])
                if (e.cap > 0 && dis[u] + e.cost < dis[e.to]) {
                    dis[e.to] = dis[u] + e.cost;
                    if (!inq[e.to]) { q.push(e.to); inq[e.to] = true; }
                }
        }
        for (int v = 0; v < n; v++) h[v] = dis[v] < INF ? dis[v] : 0;
    }

    pair<ll, ll> run(int s, int t) {
        ll flow = 0, cost = 0;
        while (true) {
            fill(dis.begin(), dis.end(), INF);
            dis[s] = 0;
            priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<>> pq;
            pq.push({0, s});
            while (!pq.empty()) {
                auto [d, u] = pq.top(); pq.pop();
                if (d > dis[u]) continue;
                for (int i = 0; i < (int)g[u].size(); i++) {
                    const Edge &e = g[u][i];
                    if (e.cap <= 0) continue;
                    ll nd = dis[u] + e.cost + h[u] - h[e.to];
                    if (nd < dis[e.to]) {
                        dis[e.to] = nd;
                        preV[e.to] = u;
                        preE[e.to] = i;
                        pq.push({nd, e.to});
                    }
                }
            }
            if (dis[t] == INF) break;

            for (int v = 0; v < n; v++)
                if (dis[v] < INF) h[v] += dis[v];

            ll f = INF;
            for (int v = t; v != s; v = preV[v])
                f = min(f, (ll)g[preV[v]][preE[v]].cap);
            for (int v = t; v != s; v = preV[v]) {
                Edge &e = g[preV[v]][preE[v]];
                e.cap -= f;
                g[v][e.rev].cap += f;
            }
            flow += f;
            cost += f * h[t];
        }
        return {flow, cost};
    }
};
```

复杂度 **O(f·E·log V)**。注意 `cost += f * h[t]`——更新势之后 `h[t]` 恰好等于这一轮增广路的**真实**费用。

---

## 六、二分图匹配

### 6.1 二分图的增广路：Berge 引理

二分图：顶点分成 X、Y 两个不相交集合，所有边都跨集合。
匹配：选一组边，任意两条不共享端点。

**增广路（Augmenting Path）**：一条从**未匹配点**出发、**交替**经过"非匹配边 → 匹配边 → 非匹配边 → …"、终止于另一个**未匹配点**的路径。

三个性质：

1. 长度一定是**奇数**（端点在不同集合）
2. 路径上**非匹配边比匹配边恰好多一条**
3. **把路径上所有边的"匹配 / 非匹配"状态取反**，匹配数 **+1**

**Berge 引理**：

> 一个匹配 M 是最大匹配 **⟺** 图中不存在关于 M 的增广路。

这就是二分图匹配全部算法的唯一引擎。**所有算法本质上都是"更高效地找增广路"**：

- 匈牙利：一次 DFS 找一条
- Hopcroft-Karp：一次 BFS 找一批互不相交的最短增广路
- Dinic 建图：把增广路翻译成残量网络上的路径

### 6.2 匈牙利算法

对 X 侧每个点依次尝试找增广路：

```cpp
struct BipartiteMatcher {
    int n, m;
    vector<vector<int>> g;
    vector<int> matchL, matchR, vis;
    int stamp = 0;

    BipartiteMatcher(int n, int m)
        : n(n), m(m), g(n), matchL(n, -1), matchR(m, -1), vis(m, 0) {}

    void addEdge(int u, int v) { g[u].push_back(v); }

    bool dfs(int u) {
        for (int v : g[u]) {
            if (vis[v] == stamp) continue;
            vis[v] = stamp;
            if (matchR[v] == -1 || dfs(matchR[v])) {
                matchL[u] = v;
                matchR[v] = u;
                return true;
            }
        }
        return false;
    }

    int solve() {
        int res = 0;
        for (int u = 0; u < n; u++) {
            ++stamp;
            if (dfs(u)) res++;
        }
        return res;
    }
};
```

`dfs(u)` 的语义：**为 u 找一条增广路**。u 遍历邻居 v——

- v 空闲 → 直接匹配，增广成功，`return true`
- v 已被 `matchR[v]` 占了 → 递归问那个点"你能不能挪去别处"。能挪就腾出 v

这条递归链就是增广路本身，`return true` 时沿途所有 `matchL / matchR` 被逐层改写，等价于"路径上所有边状态取反"。

`vis` 用**时间戳**（`stamp` 每轮 +1）代替清零，避免 O(m) 的 memset。

**方向口诀**：从**左部**发起 DFS，`vis` 标记**右部**，`matchR` 下标是**右部**。三者必须一致，写反了不会 WA，会**死循环 RE**。

复杂度 **O(V·E)**。

### 6.3 Hopcroft-Karp

匈牙利的瓶颈是**一次只找一条增广路**。HK 的改进：用 BFS 一次找出**一批互不相交的最短增广路**，然后一起增广。

```
1. BFS：从所有未匹配的 X 点出发，按"非匹配边 → 匹配边"分层，标 dist[]
2. 若 BFS 过程中碰到未匹配的 Y 点，说明存在增广路
3. DFS：沿 dist 严格递增的方向增广（保证走的是最短路，且各路互不冲突）
4. 重复，直到 BFS 找不到增广路
```

关键性质：每轮之后增广路长度**严格递增**，且最多只有 **O(√V)** 轮。

```cpp
struct HopcroftKarp {
    int n, m;
    vector<vector<int>> g;
    vector<int> matchL, matchR, dist;

    HopcroftKarp(int n, int m)
        : n(n), m(m), g(n), matchL(n, -1), matchR(m, -1), dist(n) {}

    void addEdge(int u, int v) { g[u].push_back(v); }

    bool bfs() {
        queue<int> q;
        for (int u = 0; u < n; u++) {
            if (matchL[u] == -1) { dist[u] = 0; q.push(u); }
            else dist[u] = -1;
        }
        bool found = false;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : g[u]) {
                int w = matchR[v];
                if (w == -1) found = true;
                else if (dist[w] == -1) { dist[w] = dist[u] + 1; q.push(w); }
            }
        }
        return found;
    }

    bool dfs(int u) {
        for (int v : g[u]) {
            int w = matchR[v];
            if (w == -1 || (dist[w] == dist[u] + 1 && dfs(w))) {
                matchL[u] = v;
                matchR[v] = u;
                return true;
            }
        }
        dist[u] = -1;
        return false;
    }

    int solve() {
        int res = 0;
        while (bfs())
            for (int u = 0; u < n; u++)
                if (matchL[u] == -1 && dfs(u)) res++;
        return res;
    }
};
```

`dist[u] = -1` 在 DFS 失败时打上，是**本轮内的剪枝**（这个点在这层已经试过了），不影响正确性，因为下一轮 `bfs()` 会重置。

复杂度 **O(E·√V)**。接口与 `BipartiteMatcher` 完全一致，可按 V·E 规模无痛切换。

### 6.4 二分图增广路 = 单位容量残量网络的增广路

这不是比喻，是**严格的等价**。把二分图建成网络：

```
S → 每个 X 点，容量 1
每条二分图边 X → Y，容量 1
每个 Y 点 → T，容量 1
```

对照关系：

| 二分图语言 | 网络流语言 |
|---|---|
| 未匹配的 X 点 | S 出发仍有剩余容量的点 |
| 未匹配的 Y 点 | 到 T 仍有剩余容量的点 |
| 匹配边 X—Y | 已饱和的 X→Y 正向边（剩余容量 0） |
| **"把 v 从 u 手里抢走"** | **走 Y→X 的反向边（退流）** |
| 增广路取反 | 沿残量路径推 1 单位流量 |
| 匹配数 | 流量值 |

匈牙利 `dfs(matchR[v])` 那句递归，在网络流视角下就是"**走 v 的反向边回到 matchR[v]，让它重新找路**"。完全同一个动作。

**推论**：因为这是**单位容量网络**，Dinic 的复杂度从一般图的 O(V²E) 降到 **O(E·√V)**，与 HK 同界。所以二分图无权最大匹配，**Dinic 和 HK 二选一都行**，Dinic 常数往往更小（多路增广写得紧凑），HK 省去建图。

一旦边**带权**，这个等价就断了——单位容量的前提没了，必须换 KM 或 MCMF。

### 6.5 KM 带权匹配

**问题**：二分图边带权，求**最大权完美匹配**。

**做法**（primal-dual，与 MCMF 同源）：

1. **顶标**：给每个点 `lx[u]`、`ly[v]`，恒满足 `lx[u] + ly[v] ≥ w[u][v]`。初始化 `lx[u] = max_v w[u][v]`，`ly[v] = 0`
2. **相等子图**：只保留 `lx[u] + ly[v] == w[u][v]` 的边。在相等子图上跑匈牙利
3. **失败则调整顶标**：设交错树覆盖了 X 侧集合 S、Y 侧集合 T，取
   ```
   delta = min{ lx[u] + ly[v] - w[u][v] | u ∈ S, v ∉ T }
   ```
   然后 `u ∈ S: lx[u] -= delta`，`v ∈ T: ly[v] += delta`。这样相等子图**扩大**（至少多进一条边）而不缩小
4. 重复 2~3 直到找到完美匹配。此时 `Σ lx + Σ ly` 就是最大权，且等于匹配权值和

**顶标 = MCMF 里的势函数 `h[]`**，`lx[u] + ly[v] ≥ w[u][v]` = `h[v] ≤ h[u] + cost(u,v)`，"相等子图" = "缩减费用为 0 的边"。同一个对偶理论的两种写法。

**复杂度**：DFS 版 O(n⁴)（实测远小于），BFS 版 O(n³)。

**限制**（决定什么时候不能用 KM）：

- **必须** |X| = |Y| 且存在完美匹配，否则要补虚点 + `-INF` 边
- **不能**求"最大权匹配但不强制匹配满"（要靠补零权虚点绕）
- **负权边**处理别扭，通常要整体加偏移
- 是 **O(n³) 矩阵**实现，稀疏图上浪费严重

**结论**：n ≤ 500、稠密、纯最大权完美匹配、非负权 → KM（常数最小）。有任何变形 → 直接上 MCMF。

**KM 完整代码本仓库暂未收录**，原因：DFS 版易错点多（`slack` 溢出、虚点处理），BFS 版实现较长，而 MCMF 模板已经能覆盖所有 KM 能解的问题且更通用。需要时优先用 [5.1](#51-spfa-版) 的 MCMF 建图替代。

### 相关定理（做题常用）

设最大匹配数为 `M`，二分图总点数为 `V`：

```
最小点覆盖数           = M
最大独立集             = V - M
最小边覆盖             = V - M      （无孤立点时）
DAG 最小路径覆盖       = 点数 - M    （拆点 i → i' 后跑匹配）
```

- **König 定理**：最大匹配数 = 最小点覆盖数
- **Hall 定理**：X 侧存在饱和所有点的匹配 ⟺ X 的任意子集 S 满足 `|N(S)| ≥ |S|`。用来证明无解

**最小点覆盖方案输出**：从所有未匹配的 X 点出发 DFS，走"非匹配边 → Y 侧、匹配边 → X 侧"，标记访问到的点。答案是**未访问的 X 点 + 已访问的 Y 点**。

---

## 七、选型速查表

| 问题 | 首选 | 备选 | 复杂度 | 不能用 |
|---|---|---|---|---|
| 非负权单源最短路 | Dijkstra（堆优化） | — | O(E log V) | SPFA（会被卡） |
| 负权单源最短路 | SPFA | Bellman-Ford | O(kE) / O(VE) | Dijkstra |
| 判负环 | SPFA + 计数 | Bellman-Ford | O(VE) | Dijkstra |
| 一般图最大流 | **Dinic** | ISAP / HLPP | O(V²E) | EK（大图会 T） |
| 二分图无权最大匹配 | **HK** 或 Dinic | 匈牙利 | O(E√V) / O(VE) | KM |
| 二分图最大权完美匹配 | **KM**（n≤500 稠密） | MCMF | O(V³) | Dinic |
| 二分图最大权匹配（可不匹配满） | **MCMF** | KM + 补零权虚点 | O(fE log V) | Dinic、纯 KM |
| 点带容量 / 需要拆点中转 | **MCMF** | Dinic（无权时） | O(fE log V) | KM |
| 最小点覆盖 / 最大独立集 | HK + König | 匈牙利 + König | O(E√V) | — |
| DAG 最小路径覆盖 | 拆点 + HK | 拆点 + Dinic | O(E√V) | — |
| 瓶颈匹配（最小化最大边权） | 二分答案 + HK | 边权排序 + 增量匹配 | O(logV · E√V) | — |

**模板库最小集**（按频率）：

1. **Dinic** —— 通用最大流，覆盖绝大多数流题
2. **MCMF（Dijkstra + 势函数版）** —— 通用费用流，比 SPFA 版稳
3. **Hopcroft-Karp** —— 二分图专用，省建图
4. **SPFA** —— 负权最短路 + 判负环 + MCMF 初始势函数

匈牙利和 EK 不必单独存：匈牙利是 HK 的退化版，EK 是 Dinic 的退化版。

---

## 八、常见挂点

1. **MCMF 忘算初始势函数**
   原始图有负权边时必须先跑一遍 SPFA/Bellman-Ford 得到 `h[]`。漏了不报错，只会 WA。

2. **Dinic 忘记重置当前弧**
   `it[]` 必须在**每次 BFS 之后**清零，不是每次 DFS 之后。清错位置会漏流。

3. **`dfs` 返回 0 时没有正确剪枝**
   Dinic 的 DFS 里，若某条边推不动要继续尝试下一条（`for` 循环不 break），`it[u]` 的自增由 `int &i` 自动完成。手动写 `i++` 容易和引用冲突。

4. **匈牙利左右部搞反**
   从左部发起 DFS、`vis` 标记右部、`matchR` 下标是右部，三者必须一致。写反 → **死循环 RE**，不是 WA。

5. **递归深度爆栈**
   `dfs(matchR[v])`、Dinic 的 `dfs`、KM 的 `dfs` 最坏递归 O(V) 层。V ≥ 1e5 时要开栈或改显式栈。V ≤ 5000 不用管。

6. **INF 取值溢出**
   `INF + w` 溢出是经典错误。用 `1LL << 60`，不要用 `LLONG_MAX`。KM 的 `slack` 数组尤其容易踩。

7. **SPFA 用在非负权图上**
   会被网格图 / 菊花图 / 构造数据卡到 O(VE)。边权非负一律 Dijkstra。

8. **二分图匹配用 Dinic 时把容量建成 INF**
   必须是**单位容量 1**，才能享受 O(E√V) 的单位容量网络界。建成 INF 会退化到 O(V²E)。

9. **反向边忘记加**
   `addEdge` 里正向 `cap`、反向 `0`，成对出现。费用流反向边费用是 `-cost`，不是 `cost`。

10. **KM 直接用于不完美匹配**
    KM 只会往完美匹配走。要求"可以不匹配满"时，要么补零权虚点，要么改用 MCMF 并在 `dis[t] > 0` 时提前 break。
