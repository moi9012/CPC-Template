#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;

const ll NTT_MOD = 998244353;
const ll G = 3;  // 原根

ll qpow(ll a, ll b, ll mod) {
    ll r = 1; a %= mod;
    while (b > 0) {
        if (b & 1) r = r * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return r;
}

ll inv(ll a, ll mod = NTT_MOD) {
    return qpow(a, mod - 2, mod);
}

/*
 * ============================================================
 * NTT：生成函数乘法的加速引擎
 * ============================================================
 * 
 * 【生成函数是什么】
 * 一个数列 {a0, a1, a2, ..., an-1} 对应一个多项式：
 *   A(x) = a0 + a1·x + a2·x² + ... + an-1·x^(n-1)
 * 这里 x 只是"占位符"，x^k 的系数 ak 才承载信息（方案数、计数等）。
 * 
 * 【为什么乘法 = 组合叠加】
 * 两个生成函数相乘：
 *   C(x) = A(x) · B(x)
 * 则 c_k = Σ a_i · b_j (其中 i+j=k)
 * 
 * 含义：从 A 中"选一个贡献为 i 的方案"，从 B 中"选一个贡献为 j 的方案"，
 *       两者合并后总贡献为 k 的方案数 = c_k。
 * 这就是组合计数中"分类讨论 + 乘法原理"的代数化。
 * 
 * 【NTT 为什么能加速】
 * 朴素多项式乘法：O(n²)（枚举所有 i+j=k 的对）
 * NTT 思路：
 *   1. 将系数表示转为点值表示（DFT）：在 n 个单位根处求值 → O(n log n)
 *   2. 点值相乘：对应位置直接相乘 → O(n)
 *   3. 从点值表示恢复系数（IDFT）→ O(n log n)
 * 
 * 选 n 个特殊的点（998244353 的 2^k 次单位根），使得 DFT/IDFT 可以分治 O(n log n) 完成。
 * 998244353 = 119 × 2^23 + 1，原根 G=3，支持最长 2^23 的 NTT。
 * ============================================================
 */

void ntt(vector<ll> &a, bool inverse) {
    int n = a.size();

    // ① 位逆序置换（迭代实现 Cooley-Tukey 分治的底层排列）
    // 作用：将递归的分治结构"展平"为迭代，避免递归开销
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }

    // ② 迭代分治：从长度 2 的子问题逐层合并到长度 n
    // 每一层 len，把多项式分成 len/2 对，用蝶形运算合并
    // w = G^((MOD-1)/len) 是 len 次本原单位根（DFT 的"旋转因子"）
    for (int len = 2; len <= n; len <<= 1) {
        ll w = qpow(G, (NTT_MOD - 1) / len, NTT_MOD);
        if (inverse) w = inv(w);  // 逆变换用 w 的逆元（即共轭旋转）

        for (int i = 0; i < n; i += len) {
            ll wn = 1;  // w^0, w^1, w^2, ... 依次
            for (int j = 0; j < len / 2; ++j) {
                ll u = a[i + j];
                ll v = a[i + j + len / 2] * wn % NTT_MOD;
                // 蝶形运算：将两个子问题的结果合并
                a[i + j] = (u + v) % NTT_MOD;
                a[i + j + len / 2] = (u - v + NTT_MOD) % NTT_MOD;
                wn = wn * w % NTT_MOD;
            }
        }
    }

    // ③ 逆变换额外步骤：除以 n（IDFT 的归一化系数）
    if (inverse) {
        ll n_inv = inv(n);
        for (auto &x : a) x = x * n_inv % NTT_MOD;
    }
}

/*
 * ============================================================
 * multiply：生成函数的乘法运算
 * ============================================================
 * 输入：两个多项式的系数数组（即两个生成函数的系数表示）
 * 输出：乘积多项式的系数数组（即"组合叠加"后的生成函数）
 * 
 * 例子：
 *   A(x) = 1 + 2x + 3x²  →  a = [1, 2, 3]
 *   B(x) = 1 + 1x        →  b = [1, 1]
 *   C(x) = A(x)·B(x) = 1 + 3x + 5x² + 3x³  →  c = [1, 3, 5, 3]
 * 
 * 组合含义：如果 a[i] 表示"贡献为 i 的方案数"，b[j] 同理，
 *           则 c[k] = Σ a[i]·b[k-i] = 总贡献为 k 的方案数。
 * ============================================================
 */
vector<ll> multiply(vector<ll> a, vector<ll> b) {
    int rs = a.size() + b.size() - 1;  // 结果多项式的项数
    int n = 1;
    while (n < rs) n <<= 1;  // 补零到 2 的幂（NTT 要求长度为 2^k）
    a.resize(n);
    b.resize(n);

    ntt(a, false);   // 系数表示 → 点值表示（DFT）
    ntt(b, false);   // 系数表示 → 点值表示（DFT）

    // 点值表示下，乘法就是逐点相乘（O(n)）
    // 这一步是 NTT 加速的核心：把 O(n²) 的卷积变成 O(n) 的点乘
    for (int i = 0; i < n; ++i)
        a[i] = a[i] * b[i] % NTT_MOD;

    ntt(a, true);    // 点值表示 → 系数表示（IDFT）
    a.resize(rs);    // 截掉多余的零
    return a;
}

int main() {
    int n, m;
    cin >> n >> m;
    
    // 读入两个生成函数的系数
    vector<ll> a(n), b(m);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < m; i++) cin >> b[i];
    
    // 计算生成函数的乘积 = 组合叠加
    vector<ll> c = multiply(a, b);
    
    // 输出结果多项式的系数（即"总贡献为 k 的方案数"）
    for (auto i : c) cout << i << ' ';
    cout << '\n';
}

/*
 * ============================================================================================
 * File Description: C++ Template for Competitive Programming (CPC)
 * Template Source: https://github.com/moi9012/CPC-Template
 * Compiler Version: C++17 / C++20
 * Author Notes: Includes common headers, macros, fast I/O, and frequently used data structures.
 *               Suitable for platforms like Codeforces and CodeChef.
 * Author: Maro0nrk
 * ============================================================================================
 */