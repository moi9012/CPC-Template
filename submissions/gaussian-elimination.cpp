
#include <bitset>
#include <cmath>
#include <vector>

namespace CPCL {
namespace Gaussian {

using std::fabs;
using std::swap;
using ll = long long;

// 高斯消元竞赛模板
// 包含三种版本：实数（Gauss-Jordan）、异或方程组（bitset）、模质数

/* ==================== 一、实数高斯消元（Gauss-Jordan） ==================== */

inline constexpr double EPS = 1e-8;

// a : 增广矩阵，n 行 (n+1) 列
//     a[i][0..n-1] 为第 i 个方程的系数，a[i][n] 为右端常数项
//     函数返回后，若为唯一解，解就地存放在 a[i][n]（即 x_i = a[i][n]）
// n : 方程个数 = 未知数个数（方阵情形）
// 返回值 : 0 = 唯一解    1 = 无穷多解（存在自由元）    2 = 无解
inline int gauss(std::vector<std::vector<double>> &a, int n) {
  int r = 0;  // r : 已确定的主元行数，即当前矩阵的秩
  for (int c = 0; c < n && r < n;
       c++) {  // c : 当前处理的列号，也就是未知数 x_c 的下标
    // ---- 选主元：在 [r, n) 行中找该列绝对值最大的行，减小浮点误差 ----
    int t = r;  // t : 主元所在行号
    for (int i = r + 1; i < n; i++)
      if (fabs(a[i][c]) > fabs(a[t][c])) t = i;
    if (fabs(a[t][c]) < EPS) continue;  // 该列全为 0 → x_c 是自由元，跳过
    swap(a[t], a[r]);

    // ---- 归一化主元行：把 a[r][c] 变成 1 ----
    // j 从 n 倒序到 c，保证除法过程中 a[r][c] 仍是原始值
    for (int j = n; j >= c; j--) a[r][j] /= a[r][c];

    // ---- 消去其它所有行的第 c 列（Gauss-Jordan：上下都消，直接得到解） ----
    for (int i = 0; i < n; i++) {
      if (i == r) continue;
      double k = a[i][c];  // k : 消去倍率
      if (fabs(k) < EPS) continue;
      for (int j = n; j >= c; j--) a[i][j] -= k * a[r][j];
    }
    r++;
  }

  if (r < n) {
    // 有自由元。检查剩余行：系数全 0 但常数项非 0 → 矛盾方程 → 无解
    for (int i = r; i < n; i++)
      if (fabs(a[i][n]) > EPS) return 2;
    return 1;
  }
  return 0;
}

// 行列式版本：只做向下消元（高斯消元而非 Gauss-Jordan），主元相乘即为行列式
// a : n 阶方阵（不含常数列），按值传入不修改原数组    返回值 : det(a)，奇异时返回 0
inline double determinant(std::vector<std::vector<double>> a, int n) {
  double det = 1.0;  // det : 累积的主元乘积
  int sgn = 1;       // sgn : 交换行带来的符号翻转
  for (int c = 0; c < n; c++) {
    int t = c;  // t : 主元行
    for (int i = c + 1; i < n; i++)
      if (fabs(a[i][c]) > fabs(a[t][c])) t = i;
    if (fabs(a[t][c]) < EPS) return 0.0;
    if (t != c) {
      swap(a[t], a[c]);
      sgn = -sgn;
    }
    det *= a[c][c];
    for (int i = c + 1; i < n; i++) {
      double k = a[i][c] / a[c][c];  // k : 消去倍率
      for (int j = c; j < n; j++) a[i][j] -= k * a[c][j];
    }
  }
  return det * sgn;
}

/* ==================== 二、异或方程组（GF(2) 上的高斯消元） ==================== */
// 适用于 n, m 上千的 0/1 方程组，用 bitset 把消元压到 O(n*m^2/64)

inline constexpr int MAXM = 1005;  // MAXM : 未知数个数上限 + 1（多一位存常数项）

// a : n 个方程，每个是 bitset<MAXM>
//     a[i][j] (0 <= j < m) 是 x_j 的系数，a[i][m] 是右端常数项
// n : 方程个数        m : 未知数个数（允许 n != m）
// 返回值 : 0 = 唯一解（x_j = a[j][m]）    1 = 无穷多解（自由元个数 = m - r）
// 2 = 无解
inline int gauss_xor(std::vector<std::bitset<MAXM>> &a, int n, int m) {
  int r = 0;  // r : 当前秩（已确定的主元行数）
  for (int c = 0; c < m && r < n; c++) {  // c : 当前处理的未知数下标
    int t = -1;  // 该列第一个系数为 1 的行，-1 表示不存在
    for (int i = r; i < n; i++)
      if (a[i][c]) {
        t = i;
        break;
      }
    if (t == -1) continue;  // x_c 是自由元
    swap(a[r], a[t]);
    // GF(2) 上「减法」就是异或，且无需归一化（主元本来就是 1）
    for (int i = 0; i < n; i++)
      if (i != r && a[i][c]) a[i] ^= a[r];
    r++;
  }
  // 循环结束后，第 r..n-1 行的系数部分必然全为 0，因此只看常数位：为 1 即 0 = 1
  // 注意：必须先判矛盾，再判自由元。方程数 n > 未知数 m 时 r 可能等于 m，但仍有矛盾行
  for (int i = r; i < n; i++)
    if (a[i][m]) return 2;
  if (r < m) return 1;  // 存在自由元 → 无穷多解
  return 0;             // 唯一解，x_j = a[j][m]
}

/* ==================== 三、模质数意义下的高斯消元 ==================== */
// 适用于答案要对 p 取模、且 p 为质数（用费马小定理求逆元）

// a : 底数    b : 指数    p : 质数模数    返回值 : a^b mod p
inline ll qpow(ll a, ll b, ll p) {
  ll r = 1;
  a %= p;  // r : 累积结果
  while (b) {
    if (b & 1) r = r * a % p;
    a = a * a % p;
    b >>= 1;
  }
  return r;
}

// a : 增广矩阵，n 行 (n+1) 列，元素均已对 p 取模
// n : 方程个数 = 未知数个数        p : 模数（必须是质数）
// 返回值 : 0 = 唯一解（解在 a[i][n]）    1 = 无穷多解    2 = 无解
inline int gauss_mod(std::vector<std::vector<ll>> &a, int n, ll p) {
  int r = 0;                              // r : 当前秩
  for (int c = 0; c < n && r < n; c++) {  // 当前列（未知数下标）
    int t = -1;  // 主元行，-1 表示该列全 0
    for (int i = r; i < n; i++)
      if (a[i][c] % p) {
        t = i;
        break;
      }
    if (t == -1) continue;  // 自由元
    swap(a[r], a[t]);

    ll inv = qpow(a[r][c], p - 2, p);  // inv : 主元的模逆元
    for (int j = n; j >= c; j--) a[r][j] = a[r][j] * inv % p;

    for (int i = 0; i < n; i++) {
      if (i == r || !a[i][c]) continue;
      ll k = a[i][c];  // 消去倍率
      for (int j = n; j >= c; j--)
        a[i][j] = (a[i][j] - k * a[r][j] % p + p) % p;
    }
    r++;
  }
  if (r < n) {
    for (int i = r; i < n; i++)
      if (a[i][n] % p) return 2;
    return 1;
  }
  return 0;
}

}  // namespace Gaussian
}  // namespace CPCL


#include <cstdio>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;
using namespace CPCL::Gaussian;

int main(int argc, char **argv) {
#ifdef CPCL_FILE_IO
  if (argc > 1) {
    string base = argv[1];
    freopen((base + ".in").c_str(), "r", stdin);
    freopen((base + ".out").c_str(), "w", stdout);
  }
#endif
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int T;
  if (!(cin >> T)) return 0;
  while (T--) {
    int type;
    cin >> type;
    if (type == 1) {
      int n;
      cin >> n;
      vector<vector<double>> a(n, vector<double>(n + 1));
      for (auto &row : a)
        for (double &x : row) cin >> x;
      int status = gauss(a, n);
      cout << status << '\\n';
      if (status == 0) {
        cout << fixed << setprecision(6);
        for (int i = 0; i < n; ++i) cout << a[i][n] << (i + 1 == n ? '\\n' : ' ');
      }
    } else if (type == 2) {
      int n;
      cin >> n;
      vector<vector<double>> a(n, vector<double>(n));
      for (auto &row : a)
        for (double &x : row) cin >> x;
      cout << fixed << setprecision(6) << determinant(a, n) << '\\n';
    } else if (type == 3) {
      int n, m;
      cin >> n >> m;
      vector<bitset<MAXM>> a(n);
      for (int i = 0; i < n; ++i) {
        string s;
        cin >> s;
        for (int j = 0; j <= m; ++j) a[i][j] = s[j] - '0';
      }
      int status = gauss_xor(a, n, m);
      cout << status << '\\n';
      if (status == 0) {
        for (int i = 0; i < m; ++i) cout << int(a[i][m]) << (i + 1 == m ? '\\n' : ' ');
      }
    } else if (type == 4) {
      int n;
      ll p;
      cin >> n >> p;
      vector<vector<ll>> a(n, vector<ll>(n + 1));
      for (auto &row : a)
        for (ll &x : row) cin >> x;
      int status = gauss_mod(a, n, p);
      cout << status << '\\n';
      if (status == 0) {
        for (int i = 0; i < n; ++i) cout << a[i][n] << (i + 1 == n ? '\\n' : ' ');
      }
    }
  }
  return 0;
}
