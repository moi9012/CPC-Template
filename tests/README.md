# CPCL Algorithm Test Standard

Each problem test is a pair: `NAME.in` is input, `NAME.ans` is expected output, and the driver writes `NAME.out`. The Python comparator runs each case independently in a temporary directory and reports the exact failing case.

File redirection belongs only in `main` and is enabled by `CPCL_FILE_IO`. Online judge builds omit this macro and use stdin/stdout. Library headers never redirect streams.

Data-structure suites use a 2-second per-case timeout. Mature suites target 20–100 cases, roughly half designed and half deterministic random. Include boundary sizes, adversarial patterns, overflow-sensitive values, and fixed seeds. Local regression data is independently generated project data, not official hidden judge data.

| Module | Reference problem | Cases | Designed / random | Timeout |
|---|---|---:|---:|---:|
| DSU | [CSES 1676 — Road Construction](https://cses.fi/problemset/task/1676/) | 25 | 15 / 10 | 2 s |
| BIT | [CSES 1648 — Dynamic Range Sum Queries](https://cses.fi/problemset/task/1648/) | 25 | 15 / 10 | 2 s |
| Segment Tree | [CSES 1649 — Dynamic Range Minimum Queries](https://cses.fi/problemset/task/1649/) | 25 | 15 / 10 | 2 s |
| Lazy Segment Tree | Range Add / Range Sum | 25 embedded scenarios | Designed + deterministic random | 2 s |
| Sparse Table | Static Range Minimum and Maximum Queries | 25 embedded scenarios, 7,000 queries | Designed + deterministic random | 2 s |
| Dijkstra | [CSES 1671 — Shortest Routes I](https://cses.fi/problemset/task/1671/) | 25 graphs, 6,662 edges | 5 designed / 20 deterministic random | 2 s |
| LCA | [CSES 1688 — Company Queries II](https://cses.fi/problemset/task/1688/) (multi-case fixture adaptation) | 25 trees, 7,201 queries | 5 designed / 20 deterministic random | 2 s |
| Tree Diameter | [CSES 1131 — Tree Diameter](https://cses.fi/problemset/task/1131/) (multi-case fixture adaptation) | 25 trees | 5 designed / 20 deterministic random | 2 s |
| Euler Tour | [CSES 1137 — Subtree Queries](https://cses.fi/problemset/task/1137/) (multi-case fixture adaptation) | 25 trees, 7,000 operations | 5 designed / 20 deterministic random | 2 s |
| Heavy-Light Decomposition | Path Add / Path Sum / Subtree Add / Subtree Sum | 25 trees, 7,550 operations | 5 designed / 20 deterministic random | 2 s |
| Dinic | Maximum Flow / Minimum Cut (directed and undirected edges) | 104 graphs | 4 designed / 100 deterministic random | 2 s |
| MCMF | Minimum-Cost Maximum Flow / Maximum Gain | 103 networks | 3 designed / 100 deterministic random | 2 s |
| Tarjan / TwoSAT | SCC / 2-SAT feasibility | 104 formulas | 4 designed / 100 deterministic random | 2 s |
| Linear Sieve | Prime enumeration up to n | 108 limits | 8 designed / 100 deterministic random | 2 s |
| Euler Phi / Mobius | Values of phi(i) and mu(i), 1 <= i <= n | 107 limits | 7 designed / 100 deterministic random | 2 s |
| Euclidean Algorithms | GCD / Extended GCD / floor_sum | 306 operations | 6 designed / 300 deterministic random | 2 s |
| Modular Arithmetic | Binary exponentiation / Fermat inverse / linear inverse sieve | 304 operations | 4 designed / 300 deterministic random | 2 s |

Sparse Table fixtures can be regenerated with `python3 tests/generate_sparse_table.py`. Expected answers are computed by direct scanning.

Dijkstra fixtures can be regenerated with `python3 tests/generate_dijkstra.py`. Expected shortest distances are computed with Bellman-Ford.

LCA fixtures can be regenerated with `python3 tests/generate_lca.py`. Expected ancestors are computed by parent/depth climbing, independently of binary lifting.

Standalone submissions are compiled without CPCL include paths and tested against the same fixtures.

Tree Diameter fixtures can be regenerated with `python3 tests/generate_tree_diameter.py`. Expected diameters are computed with an independent two-sweep BFS.

Euler Tour fixtures can be regenerated with `python3 tests/generate_euler_tour.py`. Expected subtree sums are computed by directly scanning each flattened subtree interval.

Heavy-Light Decomposition fixtures can be regenerated with `python3 tests/generate_heavy_light_decomposition.py`. Expected path and subtree sums are computed by explicitly traversing the corresponding vertices, independently of HLD and the segment tree.

Dinic fixtures can be regenerated with `python3 tests/generate_dinic.py`. Expected maximum flows are computed by exhaustive minimum-cut enumeration on small graphs.

MCMF fixtures can be regenerated with `python3 tests/generate_mcmf.py`. Expected flow and cost results are computed by exhaustive enumeration of feasible edge flows on small directed acyclic networks.

Tarjan / TwoSAT fixtures can be regenerated with `python3 tests/generate_tarjan.py`. Expected satisfiability is computed by exhaustive Boolean assignments. The standalone TwoSAT submission is validated with a checker that accepts any satisfying assignment.

Linear Sieve fixtures can be regenerated with `python3 tests/generate_prime_sieve.py`. Expected primes are computed independently by trial division.

Euler Phi / Mobius fixtures can be regenerated with `python3 tests/generate_phi_mobius.py`. Expected values are computed independently using gcd counting and prime factorization.

Euclidean algorithm fixtures can be regenerated with `python3 tests/generate_euclid.py`. Expected GCD values use Python's gcd; floor sums are computed by direct iteration.

Modular arithmetic fixtures can be regenerated with `python3 tests/generate_modular_arithmetic.py`. Expected modular powers and inverses are computed with Python's three-argument `pow`.
