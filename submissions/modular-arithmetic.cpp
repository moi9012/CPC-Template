#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll qpow(ll a, ll b, ll p) {
  ll res = 1 % p;
  a %= p;
  while (b > 0) {
    if (b & 1) res = res * a % p;
    a = a * a % p;
    b >>= 1;
  }
  return res;
}

ll inv(ll a, ll p) { return qpow(a, p - 2, p); }

vector<ll> get_inv(int n, ll p) {
  vector<ll> f(n + 1);
  f[1] = 1;
  for (int i = 2; i <= n; ++i)
    f[i] = (p - (p / i) * f[p % i] % p) % p;
  return f;
}

int main(int argc, char** argv) {
#ifdef CPCL_FILE_IO
  if (argc != 2) return 2;
  string name = argv[1];
  if (freopen((name + ".in").c_str(), "r", stdin) == nullptr) return 2;
  if (freopen((name + ".out").c_str(), "w", stdout) == nullptr) return 2;
#endif
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int tests;
  if (!(cin >> tests)) return 0;
  while (tests--) {
    int type;
    ll a, b, p;
    cin >> type;
    if (type == 1) {
      cin >> a >> b >> p;
      cout << qpow(a, b, p) << '\n';
    } else if (type == 2) {
      cin >> a >> p;
      cout << inv(a, p) << '\n';
    } else {
      int n;
      cin >> n >> p;
      const auto values = get_inv(n, p);
      for (int i = 1; i <= n; ++i)
        cout << (i == 1 ? "" : " ") << values[i];
      cout << '\n';
    }
  }
}
