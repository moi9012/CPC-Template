#pragma once
#include <algorithm>
#include <cassert>
#include <functional>
#include <limits>
#include <vector>
namespace CPCL {
// Iterative monoid segment tree. 0-based indices; query(l,r) uses [l,r).
// Build O(n), point assignment O(log n), range query O(log n).
// Default operation: minimum; default identity: numeric_limits<T>::max().
template<class T, class Op = std::function<T(const T&, const T&)>>
class SegmentTree {
 public:
  explicit SegmentTree(int n, T identity = std::numeric_limits<T>::max(),
      Op op = [](const T& a,const T& b){ return std::min(a,b); })
      : n_(n), size_(1), identity_(identity), op_(op) {
    while(size_<n_) size_<<=1;
    tree_.assign(size_*2,identity_);
  }
  explicit SegmentTree(const std::vector<T>& a,
      T identity = std::numeric_limits<T>::max(),
      Op op = [](const T& x,const T& y){ return std::min(x,y); })
      : n_(static_cast<int>(a.size())), size_(1), identity_(identity), op_(op) {
    while(size_<n_) size_<<=1;
    tree_.assign(size_*2,identity_);
    for(int i=0;i<n_;++i) tree_[size_+i]=a[i];
    for(int i=size_-1;i;--i) tree_[i]=op_(tree_[i<<1],tree_[i<<1|1]);
  }
  int size() const { return n_; }
  void set(int p,const T& value) {
    assert(0<=p && p<n_);
    p+=size_; tree_[p]=value;
    while(p>>=1) tree_[p]=op_(tree_[p<<1],tree_[p<<1|1]);
  }
  const T& get(int p) const { assert(0<=p && p<n_); return tree_[size_+p]; }
  T query(int l,int r) const {
    assert(0<=l && l<=r && r<=n_);
    T x=identity_,y=identity_;
    for(l+=size_,r+=size_;l<r;l>>=1,r>>=1) {
      if(l&1) x=op_(x,tree_[l++]);
      if(r&1) y=op_(tree_[--r],y);
    }
    return op_(x,y);
  }
 private:
  int n_,size_;
  T identity_;
  Op op_;
  std::vector<T> tree_;
};
} // namespace CPCL
