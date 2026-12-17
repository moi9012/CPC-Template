#include <bits/stdc++.h>
using namespace std;
using ll = long long;

vector<int> primes;
vector<bool> is_comp;

void get_primes(int n) {
  primes.clear();
  is_comp.assign(n + 1, false);
  for (int i = 2; i <= n; ++i) {
    if (!is_comp[i]) primes.push_back(i);
    for (int p : primes) {
      if ((ll)i * p > n) break;
      is_comp[i * p] = true;
      if (i % p == 0) break;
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
    get_primes(n);
    cout << primes.size();
    for (int p : primes) cout << ' ' << p;
    cout << '\n';
  }
}
