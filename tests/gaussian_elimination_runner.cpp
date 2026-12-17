#include <bitset>
#include <iomanip>
#include <iostream>
#include <vector>

#include "CPCL/Math/GaussianElimination.hpp"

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
      cout << status << '\n';
      if (status == 0) {
        cout << fixed << setprecision(6);
        for (int i = 0; i < n; ++i) cout << a[i][n] << (i + 1 == n ? '\n' : ' ');
      }
    } else if (type == 2) {
      int n;
      cin >> n;
      vector<vector<double>> a(n, vector<double>(n));
      for (auto &row : a)
        for (double &x : row) cin >> x;
      cout << fixed << setprecision(6) << determinant(a, n) << '\n';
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
      cout << status << '\n';
      if (status == 0) {
        for (int i = 0; i < m; ++i) cout << int(a[i][m]) << (i + 1 == m ? '\n' : ' ');
      }
    } else if (type == 4) {
      int n;
      ll p;
      cin >> n >> p;
      vector<vector<ll>> a(n, vector<ll>(n + 1));
      for (auto &row : a)
        for (ll &x : row) cin >> x;
      int status = gauss_mod(a, n, p);
      cout << status << '\n';
      if (status == 0) {
        for (int i = 0; i < n; ++i) cout << a[i][n] << (i + 1 == n ? '\n' : ' ');
      }
    }
  }
  return 0;
}
