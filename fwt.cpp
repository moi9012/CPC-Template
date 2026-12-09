#include <cstdio>
#include <algorithm>
using namespace std;

const int P = 998244353, N = 1 << 18;
int a[N], b[N], m;

void fwt_or(int *a, int op) {
    for (int x = 2; x <= m; x <<= 1) {
        int k = x >> 1;
        for (int i = 0; i < m; i += x)
            for (int j = 0; j < k; j++)
                a[i+j+k] = (a[i+j+k] + (long long)a[i+j] * op) % P;
    }
}

void fwt_and(int *a, int op) {
    for (int x = 2; x <= m; x <<= 1) {
        int k = x >> 1;
        for (int i = 0; i < m; i += x)
            for (int j = 0; j < k; j++)
                a[i+j] = (a[i+j] + (long long)a[i+j+k] * op) % P;
    }
}

void fwt_xor(int *a, int inv) {
    for (int x = 2; x <= m; x <<= 1) {
        int k = x >> 1;
        for (int i = 0; i < m; i += x)
            for (int j = 0; j < k; j++) {
                int s1 = a[i+j], s2 = a[i+j+k];
                a[i+j]   = (s1 + s2) % P;
                a[i+j+k] = (s1 - s2 + P) % P;
                if (inv) {
                    a[i+j] = (long long)a[i+j] * inv % P;
                    a[i+j+k] = (long long)a[i+j+k] * inv % P;
                }
            }
    }
}

void solve(void (*f)(int*, int), int inv_fwd = 1, int inv_inv = 0) {
    static int x[N], y[N];
    for (int i = 0; i < m; i++) x[i] = a[i], y[i] = b[i];
    f(x, inv_fwd); f(y, inv_fwd);
    for (int i = 0; i < m; i++) x[i] = (long long)x[i] * y[i] % P;
    f(x, inv_inv);
    for (int i = 0; i < m; i++) printf("%d ", x[i]);
    putchar('\n');
}

int main() {
    int n;
    scanf("%d", &n);
    m = 1 << n;
    for (int i = 0; i < m; i++) scanf("%d", &a[i]);
    for (int i = 0; i < m; i++) scanf("%d", &b[i]);

    solve(fwt_or, 1, P - 1);
    solve(fwt_and, 1, P - 1);
    solve(fwt_xor, 1, (P + 1) / 2);
    return 0;
}

/*
 * ============================================================================================
 * File Description: C++ Template for Competitive Programming (CPC)
 * Template Source: https://github.com/moi9012/CPC-Template
 * Compiler Version: C++98 / C++11 / C++ 14 / C++17 / C++20 / C++23 / C++26
 * Author Notes: Includes common headers, macros, fast I/O, and frequently used data structures.
 *               Suitable for platforms like AtCoder, Codeforces, Nowcoder and Luogu. 
 * Author: Maro0nrk
 * ============================================================================================
 */