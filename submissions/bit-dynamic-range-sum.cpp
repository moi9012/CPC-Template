#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

// Standalone OJ version of the original 1-based CPCL::BIT interface.
namespace CPCL {
template <class T = long long>
class BIT {
 public:
  int n;
  std::vector<T> tr;

  explicit BIT(int _n = 0) : n(_n), tr(n + 1, T{}) {}

  explicit BIT(const std::vector<T>& values)
      : n(static_cast<int>(values.size())), tr(n + 1, T{}) {
    for (int i = 1; i <= n; ++i) {
      tr[i] += values[i - 1];
      const int p = i + lowbit(i);
      if (p <= n) tr[p] += tr[i];
    }
  }

  int lowbit(int x) const { return x & -x; }

  void add(int x, T c) {
    for (; x <= n; x += lowbit(x)) tr[x] += c;
  }

  T query(int x) const {
    T res{};
    for (; x > 0; x -= lowbit(x)) res += tr[x];
    return res;
  }

  T query(int l, int r) const { return query(r) - query(l - 1); }

 private:
};
}  // namespace CPCL

int main(int argc, char** argv) {
#ifdef CPCL_FILE_IO
  if (argc != 2) return 2;
  const std::string name = argv[1];
  if (std::freopen((name + ".in").c_str(), "r", stdin) == nullptr) return 2;
  if (std::freopen((name + ".out").c_str(), "w", stdout) == nullptr) return 2;
#endif
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, q;
  if (!(std::cin >> n >> q)) return 0;
  std::vector<long long> a(n);
  for (auto& x : a) std::cin >> x;
  CPCL::BIT<long long> bit(a);

  while (q--) {
    int type, x;\n    long long y;
    std::cin >> type >> x >> y;
    if (type == 1) {
      bit.add(x, static_cast<long long>(y) - a[x - 1]);
      a[x - 1] = y;
    } else {
      std::cout << bit.query(x, y) << '\\n';
    }
  }
}
