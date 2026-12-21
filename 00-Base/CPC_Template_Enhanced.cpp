/*
 * ============================================================================================
 * File Description: C++ Template for Competitive Programming (CPC)
 * Template Source: https://github.com/moi9012/CPC-Template
 * Compiler Version: C++17 / C++20 / C++23 / C++26
 * Author Notes: Includes common headers, macros, fast I/O, and frequently used
 * data structures. Suitable for platforms like AtCoder, Codeforces, Nowcoder
 * and Daimayuan. Author: Maro0nrk
 * ============================================================================================
 */
#include <algorithm>   // IWYU pragma: keep
#include <bitset>      // IWYU pragma: keep
#include <climits>     // IWYU pragma: keep
#include <cmath>       // IWYU pragma: keep
#include <cstdio>      // IWYU pragma: keep
#include <cstring>     // IWYU pragma: keep
#include <functional>  // IWYU pragma: keep
#include <iostream>    // IWYU pragma: keep
#include <map>         // IWYU pragma: keep
#include <numeric>     // IWYU pragma: keep
#include <queue>       // IWYU pragma: keep
#include <set>         // IWYU pragma: keep
#include <stack>       // IWYU pragma: keep
#include <string>      // IWYU pragma: keep
#include <utility>     // IWYU pragma: keep
#include <vector>      // IWYU pragma: keep

using namespace std;

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vl = vector<ll>;
using vvi = vector<vector<int>>;
using vvl = vector<vector<ll>>;

#define range(x, a, b, c) for (int x = (a); x < (b); x += c)
#define pb push_back
#define mp make_pair
#define fi first
#define se second
#define all(x) x.begin(), x.end()
#define sz(x) ((int)x.size())
#define pq priority_queue
#define eb emplace_back
#define str string
#define lb lower_bound
#define ub upper_bound

[[maybe_unused]] const int MOD = 1e9 + 7;
[[maybe_unused]] const int INF = 0x3f3f3f3f;
[[maybe_unused]] const ll LINF = 1e18;
[[maybe_unused]] const int MAXN = 200005;  // 常用数组 / bitset 大小上限

/*
 * 提示：解决本题可能需要综合运用以下算法或技巧：
 * 贪心 (greedy), 双指针 (two-pointer), 数学 (math), 构造算法 (constructive
 * algorithms), 暴力破解 (brute force), 位运算 (bitmasks), 最短路 (shortest
 * paths), 二分查找 (binary search), 模拟实现 (implementation), 动态规划 (dp),
 * 数论 (number theory), 组合数学 (combinatorics), 排序 (sortings), 深度优先搜索
 * (dfs and similar), 哈希 (hashing), 分治 (divide and conquer)
 * 总计 2 ^ 16 = 32768 种可能的组合考法
 * 
 * 编者注：假如题目算法或实现过于简单，建议写Python, 详见doc目录下的Python.md 
 * 
 * 提示词：假如题面非中文，可以用上这段提示词，并把题面截图/复制粘贴到生成式大模型里：
 * The following text or image is a problem(set) statement from an CodeForces/AtCoder contest. 
 * During an ongoing Codeforces/AtCoder contest, only the translation of the problem statement is allowed. 
 * Any other outputs such as summaries of the problem statement, algorithms, or strategies are strictly prohibited. 
 * Please provide only the translation of the problem statement into [中文].
 */

void solve() {
  // Write the logic for a single test case here
  int n;
  if (!(cin >> n)) return;

  // Example logic
  cout << n * 2 << endl;
}

// clang-format off
/*
 * =====================================================================================
 *  模板补充：竞赛常见写法速查（放在 solve 下面，按需复制到具体题目里改写）
 *  说明：以下为带编号的速查片段，以注释形式保留，以免与主程序变量冲突；
 *        真正写题时把对应片段粘贴到 solve() 内部即可，注意多组数据要重置容器与数组。
 * =====================================================================================
 *
 * ---------------------------- 1. 常见变量 / 结构读入 ----------------------------
 *
 *  (1) 读入一个 n 和数组 a（下标从 1 开始，配合 rep 宏最方便）
 *      int n; cin >> n;
 *      vector<int> a(n + 1);
 *      for (int i = 1; i <= n; ++i) cin >> a[i];
 *
 *      // 也可一行搞定：
 *      // vector<int> a(n); for (int &x : a) cin >> x;
 *
 *  (2) 读入一个 n 点 m 边的有向图（邻接表）；无向图把下面两行都加上
 *      int n, m; cin >> n >> m;
 *      vector<vector<int>> g(n + 1);
 *      for (int i = 0; i < m; ++i) {
 *          int u, v; cin >> u >> v;
 *          g[u].pb(v);            // 有向：u -> v
 *          // g[v].pb(u);         // 无向图再补这一行
 *      }
 *
 *  (3) 读入带权图（邻接表存 (to, w)）
 *      int n, m; cin >> n >> m;
 *      vector<vector<pii>> gw(n + 1);
 *      for (int i = 0; i < m; ++i) {
 *          int u, v, w; cin >> u >> v >> w;
 *          gw[u].pb({v, w});
 *          // gw[v].pb({u, w});  // 无向
 *      }
 *
 *  (4) 读入二维网格 / 矩阵
 *      int n, m; cin >> n >> m;
 *      vector<string> grid(n);
 *      for (int i = 0; i < n; ++i) cin >> grid[i];
 *      // 整数矩阵：vector<vector<int>> mat(n, vector<int>(m)); 双重循环 cin
 *
 *  (5) 读到 EOF（不确定组数）：while (cin >> x) { ... }
 *      读到一行（含空格）：string line; getline(cin, line);
 *
 * ---------------------------- 2. std::function 写 DFS（多组数据友好） ----------------------------
 *
 *      把 visited / dist / 父节点等状态放在 solve 局部，每组数据自动重建，天然不残留；
 *      dfs 用 function 递归捕获这些局部变量。
 *
 *      vector<vector<int>> g(n + 1);
 *      // ... 建图（见 1.(2)） ...
 *
 *      vector<int> vis(n + 1, 0);          // 每解一次 solve 都会重新清零，无需手动 memset
 *      auto dfs = [&](auto &&self, int u, int fa) -> void {
 *          vis[u] = 1;
 *          for (int v : g[u]) {
 *              if (v == fa) continue;      // 树形：跳过父亲；普通图判图用 if(vis[v]) continue;
 *              self(self, v, u);           // 泛型 lambda(Y-combinator) 写法，比 std::function 快
 *          }
 *      };
 *      dfs(dfs, 1, 0);
 *
 *      // 经典 std::function 写法（可读性最好，稍有开销，普通题够用）：
 *      function<void(int,int)> dfs2 = [&](int u, int fa) {
 *          vis[u] = 1;
 *          for (int v : g[u]) if (v != fa) dfs2(v, u);
 *      };
 *
 * ---------------------------- 3. 自定义比较：排序 / 优先队列 ----------------------------
 *
 *  (1) 排序 sort（默认升序）
 *      vector<int> v; sort(all(v));                 // 升序
 *      sort(all(v), greater<int>());                // 降序
 *
 *      // pair 自定义：先按第一关键字升序，第一相同按第二关键字降序
 *      vector<pii> p;
 *      sort(all(p), [](const pii &a, const pii &b){
 *          if (a.fi != b.fi) return a.fi < b.fi;
 *          return a.se > b.se;
 *      });
 *
 *      // 结构体自定义排序：可写 lambda（如上），或重载 < / 定义 cmp
 *      struct Node { int id, x, y; };
 *      sort(all(nd), [](const Node &a, const Node &b){
 *          if (a.x != b.x) return a.x < b.x;
 *          return a.y < b.y;
 *      });
 *
 *  (2) 优先队列 priority_queue（默认是【大顶堆】！要小顶需显式给比较）
 *      priority_queue<int> maxHeap;                                  // 大顶：top 最大
 *      priority_queue<int, vector<int>, greater<int>> minHeap;       // 小顶：top 最小
 *
 *      // pair 小顶（按 first 再 second 升序）：
 *      priority_queue<pii, vector<pii>, greater<pii>> pqP;
 *
 *      // 自定义结构体小顶：cmp 返回 true 表示 a 优先级【低于】b（与 sort 比较器方向相反，易错！）
 *      struct Cmp {
 *          bool operator()(const Node &a, const Node &b) const {
 *              return a.x > b.x;       // x 越小越先出队
 *          }
 *      };
 *      priority_queue<Node, vector<Node>, Cmp> pqNode;
 *      // 用法：pqNode.push(node); Node t = pqNode.top(); pqNode.pop();
 *
 * ---------------------------- 4. map / set 查找键值 ----------------------------
 *
 *  (1) map<K, V>：计数 / 映射
 *      map<int,int> cnt;             // 有序，O(logn)；unordered_map 平均 O(1)
 *      cnt[x]++;                     // 不存在会先插入默认值 0
 *      if (cnt.count(x)) { ... }     // 判断 key 是否存在（不改容器）
 *      auto it = cnt.find(x);        // 查找返回迭代器
 *      if (it != cnt.end()) { int k = it->fi, v = it->se; }
 *      cnt.erase(x);                 // 删除某 key
 *
 *  (2) set<T>：去重 / 有序集合
 *      set<int> s;
 *      s.insert(x);
 *      if (s.count(x)) { ... }       // 判断是否存在
 *      auto it = s.lower_bound(x);   // >= x 的第一个
 *      auto jt = s.upper_bound(x);   // >  x 的第一个
 *      s.erase(it); s.erase(x);
 *
 *      // set 的元素即 key，不能直接改：先删再插
 *      // s.erase(oldVal); s.insert(newVal);
 *
 *      // 找最接近 x 的元素（利用 lower_bound）
 *      auto p = s.lower_bound(x);
 *      // p 是 >=x 最小；若 p!=begin 则 prev(p) 是 <x 最大，二者比较即为最近
 * 
 *  ---------------------------- 4.1 map / set 查找第k大/小，复杂度O(k) ----------------------------
 *      // k 从 1 开始，标准 set / map 不支持随机访问
 *      // advance 最坏 O(k)，整体复杂度 O(k)
 *
 *      // set：第 k 小
 *      auto it1 = s.begin();
 *      advance(it1, k - 1);
 *      // *it1 即第 k 小元素，O(k)
 *
 *      // set：第 k 大
 *      auto it2 = s.rbegin();
 *      advance(it2, k - 1);
 *      // *it2 即第 k 大元素，O(k)
 *
 *      // map：第 k 小（按照 key）
 *      auto it3 = mp.begin();
 *      advance(it3, k - 1);
 *      // it3->fi 是第 k 小的 key，O(k)
 *
 *      // map：第 k 大（按照 key）
 *      auto it4 = mp.rbegin();
 *      advance(it4, k - 1);
 *      // it4->fi 是第 k 大的 key，O(k)
 *
 *      // 注意：保证 1 <= k <= 容器大小
 *      // 高频排名查询：使用 PBDS，支持 O(log n) 第 k 大 / 第 k 小
 *
 * ---------------------------- 5. bitset 初始化 / 修改 / 计数 ----------------------------
 *
 *      bitset<MAXN> bs;              // 编译期定长，栈上分配，比 vector<bool> 快且省内存
 *
 *      bs.reset();                   // 全部置 0
 *      bs.set();                     // 全部置 1
 *      bs.set(pos);                  // 把第 pos 位置 1
 *      bs.set(pos, 0);               // 把第 pos 位置 0（val 为 bool）
 *      bs.flip();                    // 全部取反
 *      bs.flip(pos);                 // 翻转第 pos 位
 *
 *      if (bs.test(pos)) { ... }     // 查询某位是否为 1（等价 bs[pos]）
 *      bool b = bs[pos];
 *      bs[pos] = 1;                  // 直接赋值某位
 *
 *      int c = bs.count();           // 统计 1 的个数
 *      bool any = bs.any();          // 是否有 1
 *      bool none = bs.none();        // 是否全 0
 *      bool allz = bs.all();         // 是否全 1（部分编译器/版本可用）
 *
 *      // 位运算与整型互转
 *      bitset<MAXN> t = bs & bs2;    // 与/或/异或：bs & bs2 / bs | bs2 / bs ^ bs2
 *      ll num = bs.to_ullong();      // 转无符号整数（位数不超 64 时安全）
 *      string str = bs.to_string();  // 转 '0'/'1' 字符串
 *
 *      // 从字符串 / 整数初始化
 *      bitset<MAXN> fromStr(string("10110"));
 *      bitset<MAXN> fromInt(123);
 *
 * ---------------------------- 6. vector 初始化 / 容量 / 修改 ----------------------------
 *
 *      vector<int> v;                     // 空 vector
 *      vector<int> v(n);                  // 大小为 n，初始值为 0
 *      vector<int> v(n, val);             // 大小为 n，初始值为 val
 *      vector<int> v(first, last);        // 从迭代器区间 [first, last) 初始化
 *      vector<int> v = {1, 2, 3};         // 列表初始化（C++11）
 *
 *      // 容量与大小
 *      int sz = v.size();                 // 当前元素个数
 *      int cap = v.capacity();            // 当前分配的存储容量（通常 >= size）
 *      bool isEmpty = v.empty();          // 是否为空
 *      v.resize(n);                       // 改变大小，多删少补（补默认值 0）
 *      v.resize(n, val);                  // 改变大小，多删少补（补 val）
 *      v.reserve(n);                      // 预分配至少 n 个元素的容量（不改变 size，防动态扩容卡常）
 *      v.shrink_to_fit();                 // 释放多余容量，使 capacity 贴近 size（C++11）
 *
 *      // 访问
 *      v[0] = 1;                          // 下标访问（不检查越界，速度快，竞赛首选）
 *      v.at(0) = 1;                       // 下标访问（检查越界，抛出 out_of_range，调试用）
 *      int f = v.front();                 // 首元素
 *      int b = v.back();                  // 尾元素
 *      int* p = v.data();                 // 获取底层连续数组指针（C++11）
 *
 *      // 修改
 *      v.push_back(val);                  // 尾部插入（发生拷贝）
 *      v.emplace_back(val);               // 尾部插入（原地构造，推荐，比 push_back 快）
 *      v.pop_back();                      // 删除尾元素（注意：不返回值！）
 *      v.clear();                         // 清空元素（size 变 0，capacity 不变）
 *
 *      // 插入与删除（⚠️ 注意：会导致插入/删除位置之后的迭代器失效）
 *      v.insert(v.begin() + i, val);       // 在第 i 个位置插入 val
 *      v.insert(v.end(), 3, val);          // 在尾部插入 3 个 val
 *      v.erase(v.begin() + i);             // 删除第 i 个元素
 *      v.erase(v.begin() + l, v.begin() + r); // 删除区间 [l, r)
 *
 *      // 经典配合 STL 算法（需 <algorithm>）
 *      sort(v.begin(), v.end());          // 升序排序
 *      v.erase(unique(v.begin(), v.end()), v.end()); // 去重（需先排序，经典三件套）
 *      auto it = lower_bound(v.begin(), v.end(), val); // 二分查找第一个 >= val 的位置
 *
 * ---------------------------- 6.1 补充：vector 常用算法 (求和 / 二分 / 第k大) ----------------------------
 *
 *      // ======================== 1. 求和 ========================
 *      // 需包含 <numeric>
 *      // ⚠️ 易错点：第三个参数 init 的类型决定累加器类型。
 *      // 若元素之和可能超过 int 范围，必须写 0LL，否则以 int 累加会溢出！
 *      long long sum = accumulate(v.begin(), v.end(), 0LL);
 *
 *      // 自定义运算（例如：求异或和）
 *      int xorsum = accumulate(v.begin(), v.end(), 0, [](int a, int b){ return a ^ b; });
 *
 *      // C++17 并行求和（OJ 兼容性差，竞赛中慎用）
 *      // long long sum = reduce(execution::par, v.begin(), v.end(), 0LL);
 *
 *      // ======================== 2. 二分查找 ========================
 *      // 需包含 <algorithm>。⚠️ 前置条件：容器必须已按相同规则排序！
 *
 *      // lower_bound: 找第一个 >= val 的位置（返回迭代器）
 *      auto it = lower_bound(v.begin(), v.end(), val);
 *      int idx = it - v.begin();          // 获取对应下标
 *      if (it != v.end()) { ... }         // 判断是否找到（若所有元素都 < val，则返回 v.end()）
 *
 *      // upper_bound: 找第一个 > val 的位置（返回迭代器）
 *      auto it2 = upper_bound(v.begin(), v.end(), val);
 *
 *      // 经典应用：统计有序数组中等于 val 的元素个数
 *      int cnt = upper_bound(v.begin(), v.end(), val) - lower_bound(v.begin(), v.end(), val);
 *
 *      // binary_search: 仅判断是否存在等于 val 的元素（返回 bool）
 *      bool has_val = binary_search(v.begin(), v.end(), val);
 *
 *      // ======================== 3. 第 k 大 / 第 k 小 ========================
 *      // 需包含 <algorithm>。平均时间复杂度 O(N)，比排序 O(N log N) 快。
 *      // ⚠️ 注意：该函数会修改原数组！若需保留原序请先拷贝。k 从 0 开始计数。
 *
 *      // 【找第 k 小】 (0-indexed，例如 k=2 表示第 3 小)
 *      int k = 2;
 *      nth_element(v.begin(), v.begin() + k, v.end());
 *      int kth_min = v[k];                // 此时 v[k] 就是第 k 小的值
 *      // 副作用：执行后 v[k] 左侧元素均 <= v[k]，右侧均 >= v[k]，但两侧不保证有序
 *
 *      // 【找第 k 大】 (0-indexed)
 *      // 方法一：传入 greater 比较器
 *      nth_element(v.begin(), v.begin() + k, v.end(), greater<int>());
 *      int kth_max = v[k];
 *
 *      // 方法二：转化为第 (n - 1 - k) 小（推荐，省去额外的比较器开销）
 *      nth_element(v.begin(), v.begin() + (v.size() - 1 - k), v.end());
 *      int kth_max2 = v[v.size() - 1 - k];
 *
 * ---------------------------- 7. priority_queue 初始化 / 操作 ----------------------------
 *
 *      // 默认是大根堆（堆顶是最大值）
 *      priority_queue<int> pq;
 *
 *      // 小根堆（需传入 greater 比较器和底层容器 vector）
 *      priority_queue<int, vector<int>, greater<int>> pq_min;
 *
 *      // 自定义结构体比较（以 Dijkstra 为例）
 *      struct Node {
 *          int u, dist;
 *          // ⚠️ 易错点：优先队列默认用 "<" 构建大根堆。
 *          // 为了让 dist 小的优先出队（小根堆），这里必须重载 ">"！
 *          bool operator<(const Node& other) const {
 *              return dist > other.dist;
 *          }
 *      };
 *      priority_queue<Node> pq_dijkstra;
 *
 *      // 从已有容器或迭代器初始化 O(N) 建堆，比逐个 push 快
 *      vector<int> v = {3, 1, 4, 1, 5};
 *      priority_queue<int> pq_v(v.begin(), v.end());
 *
 *      // 基本操作
 *      pq.push(val);                      // 插入元素 O(log N)
 *      pq.emplace(val);                   // 原地构造插入（推荐，比 push 快）
 *      int top_val = pq.top();            // 获取堆顶元素（最大/最小值），不删除
 *      pq.pop();                          // 弹出堆顶元素（注意：不返回值！只删除）
 *      int sz = pq.size();                // 元素个数
 *      bool isEmpty = pq.empty();         // 是否为空
 *
 *      // ⚠️ 常见陷阱与竞赛技巧
 *      // 1. pq 没有 clear() 方法，清空只能重新赋值：pq = priority_queue<int>();
 *      // 2. pq 没有迭代器，不能遍历，也不能用 find / erase。
 *      // 3. 删除特定元素（懒删除法 / 延迟删除）：
 *      //    用一个哈希表或数组记录"已删除"标记，每次 top() 时检查标记，
 *      //    如果已删除就 pop() 掉，直到 top() 是有效元素。常用于带修改的 Dijkstra 或 Prim。
 */
// clang-format on

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  cout.tie(nullptr);

  int t = 1;
  // If the problem has multiple test cases, uncomment the line below
  // cin >> t;

  while (t--) {
    solve();
  }

  return 0;
}

/*
 * ============================================================================================
 * File Description: C++ Template for Competitive Programming (CPC)
 * Template Source: https://github.com/moi9012/CPC-Template
 * Compiler Version: C++17 / C++20 / C++23 / C++26
 * Author Notes: Includes common headers, macros, fast I/O, and frequently used
 * data structures. Suitable for platforms like AtCoder, Codeforces, Nowcoder
 * and Daimayuan. Author: Maro0nrk
 * ============================================================================================
 */
