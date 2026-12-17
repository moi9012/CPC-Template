# BIT — Dynamic Range Sum Queries

- **Header:** `<CPCL/DS/BIT.hpp>`
- **Classic problem:** [CSES 1648 — Dynamic Range Sum Queries](https://cses.fi/problemset/task/1648/)
- **Constraints:** (1 \le n,q \le 2\cdot10^5), (1 \le x_i,u \le 10^9).
- **Official time limit:** 1 second.
- **Complexity:** point addition and prefix/range sum are (O(\log n)); vector construction is (O(n)).
- **Indexing:** CPCL BIT is 0-based. `prefix_sum(r)` sums `[0,r)`; `range_sum(l,r)` sums `[l,r)`.

For assignment `a[k] = u`, call `bit.add(k, u - a[k])`, then update the stored value. For the problem's 1-based inclusive query `[a,b]`, call `bit.range_sum(a - 1, b)`.

Use `long long`: a sum of up to (2\cdot10^5) values, each as large as (10^9), exceeds signed 32-bit range.

## OJ-ready implementation

Compile without `CPCL_FILE_IO` on an online judge; the program uses standard input and output.

```cpp
#include <bits/stdc++.h>
#include <CPCL/DS/BIT.hpp>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (auto &x : a) cin >> x;
    CPCL::BIT<long long> bit(a);
    while (q--) {
        int type, x, y;
        cin >> type >> x >> y;
        if (type == 1) {
            --x;
            bit.add(x, 1LL * y - a[x]);
            a[x] = y;
        } else {
            cout << bit.range_sum(x - 1, y) << '\\n';
        }
    }
}
```

The 25 checked-in cases comprise 15 designed cases and 10 fixed-seed random cases. Expected answers use an independent iterative segment-tree reference, not the Fenwick implementation. They are CPCL regression data, not official hidden CSES judge files. A few extra cases use zero or negative values to exercise the generic data structure beyond the CSES input bounds; these are extension tests, not valid CSES judge inputs.
