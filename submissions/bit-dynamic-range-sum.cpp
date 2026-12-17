#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

// Standalone OJ version of CPCL::FenwickTree.
// No CPCL installation or extra header files are required.
namespace CPCL {
template <class T = long long>
class BIT {
 public:
  explicit BIT(int n = 0) : n_(n), bit_(n + 1, T{}) {}
  explicit BIT(const std::vector<T>& a)
      : n_(static_cast<int>(a.size())), bit_(n_ + 1, T{}) {
    for (int i = 0; i < n_; ++i) {
      bit_[i + 1] += a[i];
      int p = (i + 1) + ((i + 1) & -(i + 1));
      if (p <= n_) bit_[p] += bit_[i + 1];
    }
  }
  void add(int i, T delta) {
    for (++i; i <= n_; i += i & -i) bit_[i] += delta;
  }
  T prefix_sum(int r) const {
    T result{};
    for (; r > 0; r -= r & -r) result += bit_[r];
    return result;
  }
  T range_sum(int l, int r) const {
    return prefix_sum(r) - prefix_sum(l);
  }
 private:
  int n_;
  std::vector<T> bit_;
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
    int type, x, y;
    std::cin >> type >> x >> y;
    if (type == 1) {
      --x;
      bit.add(x, static_cast<long long>(y) - a[x]);
      a[x] = y;
    } else {
      std::cout << bit.range_sum(x - 1, y) << '\n';
    }
  }
}
