#!/usr/bin/env python3
"""Generate deterministic Dijkstra shortest-path fixtures.

Usage: python3 tests/generate_dijkstra.py
Expected distances are calculated with Bellman-Ford, independently of Dijkstra.
"""

from pathlib import Path

OUT = Path(__file__).parent / "data" / "dijkstra-problem"
SEED = 0xD1A57A


class LCG:
    def __init__(self, seed):
        self.state = seed

    def next(self):
        self.state = (1664525 * self.state + 1013904223) & 0xFFFFFFFF
        return self.state

    def between(self, lo, hi):
        return lo + self.next() % (hi - lo + 1)


def shortest_paths_bellman_ford(n, edges):
    inf = 10**30
    dist = [inf] * n
    dist[0] = 0
    for _ in range(n - 1):
        changed = False
        for u, v, w in edges:
            if dist[u] != inf and dist[u] + w < dist[v]:
                dist[v] = dist[u] + w
                changed = True
        if not changed:
            break
    return [-1 if x == inf else x for x in dist]


def main():
    rng = LCG(SEED)
    cases = []

    # Designed cases: isolated vertices, zero weights, parallel edges,
    # self-loops, long chains, and large edge weights.
    cases.append((1, []))
    cases.append((6, [(0, 1, 7), (0, 2, 9), (0, 5, 14),
                      (1, 2, 10), (1, 3, 15), (2, 3, 11),
                      (2, 5, 2), (3, 4, 6), (5, 4, 9)]))
    cases.append((8, [(0, 1, 0), (1, 2, 0), (0, 2, 5),
                      (2, 3, 1), (3, 1, 2), (4, 5, 1)]))
    cases.append((10, [(i, i + 1, i + 1) for i in range(8)]))
    cases.append((7, [(0, 1, 10**15), (0, 1, 3), (1, 2, 10**15),
                      (2, 2, 0), (0, 3, 8), (3, 2, 1)]))

    for case_id in range(20):
        n = rng.between(20, 150)
        m = rng.between(n, min(n * 5, 700))
        edges = []
        for _ in range(m):
            u = rng.between(0, n - 1)
            v = rng.between(0, n - 1)
            w = rng.between(0, 10**9)
            edges.append((u, v, w))
        cases.append((n, edges))

    input_lines = [str(len(cases))]
    answer_lines = []
    for n, edges in cases:
        input_lines.append(f"{n} {len(edges)}")
        input_lines.extend(f"{u + 1} {v + 1} {w}" for u, v, w in edges)
        answer_lines.append(" ".join(map(str, shortest_paths_bellman_ford(n, edges))))

    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "01.in").write_text("\n".join(input_lines) + "\n", encoding="utf-8")
    (OUT / "01.ans").write_text("\n".join(answer_lines) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
