#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll gcd(ll a, ll b) { return b == 0 ? a : gcd(b, a % b); }

ll exgcd(ll a, ll b, ll& x, ll& y) {
  if (b == 0) {
    x = 1;
    y = 0;
    return a;
  }
  ll d = exgcd(b, a % b, y, x);
  y -= (a / b) * x;
  return d;
}

ll floor_sum(ll n, ll a, ll b, ll c) {
  if (n < 0) return 0;
  ll ans = 0;
  if (a >= c) {
    ans += (n * (n + 1) / 2) * (a / c);
    a %= c;
  }
  if (b >= c) {
    ans += (n + 1) * (b / c);
    b %= c;
  }
  ll m = (a * n + b) / c;
  if (m == 0) return ans;
  ans += m * n - floor_sum(m - 1, c, c - b - 1, a);
  return ans;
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
    cin >> type;
    if (type == 1) {
      ll a, b;
      cin >> a >> b;
      cout << gcd(a, b) << '\n';
    } else if (type == 2) {
      ll a, b, x, y;
      cin >> a >> b;
      cout << exgcd(a, b, x, y) << '\n';
    } else {
      ll n, a, b, c;
      cin >> n >> a >> b >> c;
      cout << floor_sum(n, a, b, c) << '\n';
    }
  }
}
