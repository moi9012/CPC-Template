#pragma once

#include <algorithm>
#include <cassert>
#include <climits>
#include <vector>

namespace CPCL {

class LazySegmentTree {
 public:
  using ll = long long;
  static constexpr ll MOD = 998244353;
  static constexpr ll NEG_INF = LLONG_MIN / 4;

  struct Node {
    int l, r;
    ll sum, max_val, b, c;
  };

  explicit LazySegmentTree(const std::vector<ll>& a)
      : n_(static_cast<int>(a.size())), tr_(4 * std::max(1, n_)) {
    if (n_ > 0) build(1, 0, n_ - 1, a);
  }

  int size() const { return n_; }

  // Apply a[i] <- b * a[i] + c on [l, r).
  // b must be non-negative so that max(b * a + c) = b * max(a) + c.
  void range_affine(int l, int r, ll b, ll c) {
    assert(0 <= l && l <= r && r <= n_);
    assert(b >= 0);
    if (l == r || n_ == 0) return;
    update(1, l, r - 1, b % MOD, c % MOD);
  }

  // Add val to every element in [l, r).
  void range_add(int l, int r, ll val) {
    range_affine(l, r, 1, val);
  }

  // Return the sum modulo MOD on [l, r).
  ll range_sum(int l, int r) {
    assert(0 <= l && l <= r && r <= n_);
    if (l == r || n_ == 0) return 0;
    return query_sum(1, l, r - 1);
  }

  // Return the maximum (without modulo) on [l, r).
  ll range_max(int l, int r) {
    assert(0 <= l && l <= r && r <= n_);
    if (l == r || n_ == 0) return NEG_INF;
    return query_max(1, l, r - 1);
  }

 private:
  int n_;
  std::vector<Node> tr_;

  static ll norm(ll x) {
    x %= MOD;
    if (x < 0) x += MOD;
    return x;
  }

  // Apply tag (b, c): a[i] <- b * a[i] + c.
  void apply_tag(int u, ll b, ll c) {
    int len = tr_[u].r - tr_[u].l + 1;
    tr_[u].sum = (b * tr_[u].sum % MOD + c * (len % MOD)) % MOD;
    tr_[u].max_val = b * tr_[u].max_val + c;
    tr_[u].b = tr_[u].b * b % MOD;
    tr_[u].c = (b * tr_[u].c % MOD + c) % MOD;
  }

  void push_down(int u) {
    if (tr_[u].b != 1 || tr_[u].c != 0) {
      apply_tag(u << 1, tr_[u].b, tr_[u].c);
      apply_tag(u << 1 | 1, tr_[u].b, tr_[u].c);
      tr_[u].b = 1;
      tr_[u].c = 0;
    }
  }

  void push_up(int u) {
    tr_[u].sum = (tr_[u << 1].sum + tr_[u << 1 | 1].sum) % MOD;
    tr_[u].max_val = std::max(tr_[u << 1].max_val,
                              tr_[u << 1 | 1].max_val);
  }

  void build(int u, int l, int r, const std::vector<ll>& a) {
    tr_[u] = {l, r, 0, NEG_INF, 1, 0};
    if (l == r) {
      tr_[u].sum = norm(a[l]);
      tr_[u].max_val = a[l];
      return;
    }
    int mid = (l + r) >> 1;
    build(u << 1, l, mid, a);
    build(u << 1 | 1, mid + 1, r, a);
    push_up(u);
  }

  void update(int u, int ql, int qr, ll b, ll c) {
    if (qr < tr_[u].l || tr_[u].r < ql) return;
    if (ql <= tr_[u].l && tr_[u].r <= qr) {
      apply_tag(u, b, c);
      return;
    }
    push_down(u);
    update(u << 1, ql, qr, b, c);
    update(u << 1 | 1, ql, qr, b, c);
    push_up(u);
  }

  ll query_sum(int u, int ql, int qr) {
    if (qr < tr_[u].l || tr_[u].r < ql) return 0;
    if (ql <= tr_[u].l && tr_[u].r <= qr) return tr_[u].sum;
    push_down(u);
    return (query_sum(u << 1, ql, qr) +
            query_sum(u << 1 | 1, ql, qr)) % MOD;
  }

  ll query_max(int u, int ql, int qr) {
    if (qr < tr_[u].l || tr_[u].r < ql) return NEG_INF;
    if (ql <= tr_[u].l && tr_[u].r <= qr) return tr_[u].max_val;
    push_down(u);
    return std::max(query_max(u << 1, ql, qr),
                    query_max(u << 1 | 1, ql, qr));
  }
};

}  // namespace CPCL
