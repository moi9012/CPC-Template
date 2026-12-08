#include <iostream>
#include <vector>
#include <random>
#include <algorithm>

std::mt19937 rng(std::random_device{}());

int randInt(int l, int r) {
    return std::uniform_int_distribution<int>(l, r)(rng);
}

std::vector<int> randArray(int n, int l, int r) {
    std::vector<int> res(n);
    for (int i = 0; i < n; ++i) res[i] = randInt(l, r);
    return res;
}

std::vector<std::vector<int>> randMatrix(int n, int m, int l, int r) {
    std::vector<std::vector<int>> res(n, std::vector<int>(m));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            res[i][j] = randInt(l, r);
    return res;
}

std::vector<std::vector<std::pair<int, int>>> randGraph(int n, int m, int w_max, bool directed = false) {
    std::vector<std::vector<std::pair<int, int>>> adj(n + 1);
    std::vector<std::pair<int, int>> edges;
    for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j)
            edges.push_back({i, j});

    std::shuffle(edges.begin(), edges.end(), rng);
    if (edges.size() > m) edges.resize(m);

    for (auto& e : edges) {
        int w = randInt(1, w_max);
        adj[e.first].push_back({e.second, w});
        if (!directed) adj[e.second].push_back({e.first, w});
    }
    return adj;
}

std::vector<std::vector<std::pair<int, int>>> randTree(int n, int w_max) {
    std::vector<std::vector<std::pair<int, int>>> adj(n + 1);
    for (int i = 2; i <= n; ++i) {
        int u = randInt(1, i - 1);
        int w = randInt(1, w_max);
        adj[u].push_back({i, w});
        adj[i].push_back({u, w});
    }
    return adj;
}

// ================= 使用示例 =================
int main() {
    // 1. 随机数：生成一个 [1, 100] 的随机整数
    std::cout << "随机数: " << randInt(1, 100) << "\n\n";

    // 2. 随机数组：长度 10，值域 [1, 50]
    auto arr = randArray(10, 1, 50);
    std::cout << "随机数组: ";
    for (int x : arr) std::cout << x << " ";
    std::cout << "\n\n";

    // 3. 随机矩阵：3 行 4 列，值域 [0, 9]
    auto mat = randMatrix(3, 4, 0, 9);
    std::cout << "随机矩阵(3x4):\n";
    for (auto& row : mat) {
        for (int x : row) std::cout << x << " ";
        std::cout << "\n";
    }
    std::cout << "\n";

    // 4. 随机无向图：5 个节点，最多 6 条边，边权上限 10
    auto g = randGraph(5, 6, 10, false);
    std::cout << "随机无向图邻接表:\n";
    for (int u = 1; u <= 5; ++u) {
        std::cout << "  " << u << " -> ";
        for (auto& [v, w] : g[u]) std::cout << "(" << v << ",w" << w << ") ";
        std::cout << "\n";
    }
    std::cout << "\n";

    // 5. 随机有向图：5 个节点，最多 6 条边，边权上限 10
    auto dg = randGraph(5, 6, 10, true);
    int dcnt = 0;
    for (int u = 1; u <= 5; ++u) dcnt += dg[u].size();
    std::cout << "随机有向图边数: " << dcnt << "\n\n";

    // 6. 随机树：6 个节点，边权上限 100
    auto tree = randTree(6, 100);
    std::cout << "随机树邻接表:\n";
    for (int u = 1; u <= 6; ++u) {
        std::cout << "  " << u << " -> ";
        for (auto& [v, w] : tree[u]) std::cout << "(" << v << ",w" << w << ") ";
        std::cout << "\n";
    }

    return 0;
}