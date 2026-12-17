#pragma once

#include <algorithm>
#include <cassert>
#include <vector>

namespace CPCL {

// Static Sparse Table for range maximum and minimum queries.
// 0-based indices; query ranges are half-open [l, r).
// Build: O(n log n), space: O(n log n), query: O(1).
class SparseTable {
 public:
  explicit SparseTable(const std::vector<long long>& values)
      : n_(static_cast<int>(values.size())) {
    log_.assign(n_ + 1, 0);
    for (int i = 2; i <= n_; ++i) {
      log_[i] = log_[i / 2] + 1;
    }

    const int levels = n_ == 0 ? 0 : log_[n_] + 1;
    min_table_.assign(levels, std::vector<long long>(n_));
    max_table_.assign(levels, std::vector<long long>(n_));

    if (n_ == 0) return;

    min_table_[0] = values;
    max_table_[0] = values;

    for (int j = 1; j < levels; ++j) {
      const int half = 1LL << (j - 1);
      const int len = half * 2;

      for (int i = 0; i + len <= n_; ++i) {
        min_table_[j][i] =
            std::min(min_table_[j - 1][i],
                     min_table_[j - 1][i + half]);
        max_table_[j][i] =
            std::max(max_table_[j - 1][i],
                     max_table_[j - 1][i + half]);
      }
    }
  }

  int size() const {
    return n_;
  }

  long long range_min(int l, int r) const {
    assert(0 <= l && l < r && r <= n_);
    const int k = log_[r - l];
    const int offset = 1LL << k;
    return std::min(min_table_[k][l], min_table_[k][r - offset]);
  }

  long long range_max(int l, int r) const {
    assert(0 <= l && l < r && r <= n_);
    const int k = log_[r - l];
    const int offset = 1LL << k;
    return std::max(max_table_[k][l], max_table_[k][r - offset]);
  }

 private:
  int n_;
  std::vector<int> log_;
  std::vector<std::vector<long long>> min_table_;
  std::vector<std::vector<long long>> max_table_;
};

}  // namespace CPCL
