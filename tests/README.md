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
| Sparse Table | Static Range Minimum and Maximum Queries | 25 embedded scenarios, 7,000 queries | Designed + deterministic random | 2 s |\n| Dijkstra | [CSES 1671 — Shortest Routes I](https://cses.fi/problemset/task/1671/) | 25 graphs, 6,662 edges | 5 designed / 20 deterministic random | 2 s |

Sparse Table fixtures can be regenerated with:

```bash
python3 tests/generate_sparse_table.py
```

The generator uses a fixed LCG seed. Expected answers are computed by direct scanning, independently of the Sparse Table implementation. The standalone submission is also compiled without the CPCL include path and tested against the same fixture.
\nDijkstra fixtures can be regenerated with `python3 tests/generate_dijkstra.py`. The generator computes expected shortest distances with Bellman-Ford, independently of the Dijkstra implementation. The standalone submission is compiled without CPCL include paths and tested against the same fixture.\n