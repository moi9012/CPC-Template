#!/usr/bin/env python3
"""Generate deterministic LCA / Company Queries II fixtures.

Usage: python3 tests/generate_lca.py
Answers are produced by parent/depth climbing, independently of binary lifting.
"""

from pathlib import Path

OUT = Path(__file__).parent / "data" / "lca-problem"
SEED = 0x1CA2026


class LCG:
    def __init__(self, seed):
        self.state = seed

    def next(self):
        self.state = (1664525 * self.state + 1013904223) & 0xFFFFFFFF
        return self.state

    def between(self, lo, hi):
        return lo + self.next() % (hi - lo + 1)


def naive_lca(u, v, parent, depth):
    while depth[u] > depth[v]:
        u = parent[u]
    while depth[v] > depth[u]:
        v = parent[v]
    while u != v:
        u = parent[u]
        v = parent[v]
    return u


def main():
    rng = LCG(SEED)
    cases = []

    # Singleton, tiny, chain, star, and balanced trees.
    cases.append([0])
    cases.append([0, 0])
    cases.append([0, 1, 2, 3, 4, 5, 6, 7, 8, 9])
    cases.append([0] + [0] * 39)
    cases.append([0] + [(v - 1) // 2 for v in range(1, 64)])

    for _ in range(20):
        n = rng.between(20, 500)
        parent = [0]
        for v in range(1, n):
            parent.append(rng.between(0, v - 1))
        cases.append(parent)

    input_lines = [str(len(cases))]
    answer_lines = []
    for parent in cases:
        n = len(parent)
        depth = [0] * n
        for v in range(1, n):
            depth[v] = depth[parent[v]] + 1

        queries = []
        q = 300 if n > 1 else 1
        for _ in range(q):
            u = rng.between(0, n - 1)
            v = rng.between(0, n - 1)
            queries.append((u, v))

        input_lines.append(f"{n} {q}")
        if n > 1:
            input_lines.append(" ".join(str(parent[v] + 1) for v in range(1, n)))
        for u, v in queries:
            input_lines.append(f"{u + 1} {v + 1}")
            answer_lines.append(str(naive_lca(u, v, parent, depth) + 1))

    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "01.in").write_text("\n".join(input_lines) + "\n", encoding="utf-8")
    (OUT / "01.ans").write_text("\n".join(answer_lines) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
