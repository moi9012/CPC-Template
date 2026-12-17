#include <bits/stdc++.h>
using namespace std;
using ll = long long;

vector<int> primes;
vector<bool> is_comp;
vector<int> phi, mu;

void get_num_theory(int n) {
  primes.clear();
  phi.assign(n + 1, 0);
  mu.assign(n + 1, 0);
  is_comp.assign(n + 1, false);
  if (n >= 1) {
    phi[1] = 1;
    mu[1] = 1;
  }
  for (int i = 2; i <= n; ++i) {
    if (!is_comp[i]) {
      primes.push_back(i);
      phi[i] = i - 1;
      mu[i] = -1;
    }
    for (int p : primes) {
      if ((ll)i * p > n) break;
      is_comp[i * p] = true;
      if (i % p == 0) {
        phi[i * p] = phi[i] * p;
        mu[i * p] = 0;
        break;
      } else {
        phi[i * p] = phi[i] * (p - 1);
        mu[i * p] = -mu[i];
      }
    }
  }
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
    int n;
    cin >> n;
    get_num_theory(n);
    cout << n;
    for (int i = 1; i <= n; ++i) cout << ' ' << phi[i];
    for (int i = 1; i <= n; ++i) cout << ' ' << mu[i];
    cout << '\n';
  }
}
