# CSES 1649 — Dynamic Range Minimum Queries

Problem: https://cses.fi/problemset/task/1649/

Maintain an array under point assignment and range minimum queries:

- `1 k u`: assign `a[k] = u`.
- `2 a b`: output the minimum on the 1-based inclusive interval `[a,b]`.

A segment tree stores the minimum of each segment. Updating one leaf recomputes its ancestors; a query visits logarithmically many nodes.

## CPCL API

```cpp
#include <CPCL/DS/SegmentTree.hpp>
vector<long long> a = {5, 2, 7, 1};
CPCL::SegmentTree<long long> st(a);
st.set(2, 9);                   // 0-based point assignment
long long ans = st.query(1, 4); // minimum on [1,4)
```

CSES update index `k` becomes `set(k - 1, u)`. Its query interval `[a,b]` becomes `query(a - 1, b)`.

## Complexity

- Build: `O(n)`
- Point assignment: `O(log n)`
- Range query: `O(log n)`
- Memory: `O(n)`

The implementation is iterative and supports a custom associative operation and identity value. The default operation is minimum. Local regression cases are independently generated project tests, not CSES hidden judge data.
