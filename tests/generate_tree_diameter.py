#!/usr/bin/env python3
"""Generate deterministic Tree Diameter fixtures (CSES 1131-style, multi-case)."""

from collections import deque
from pathlib import Path

SEED = 0x7D1A2026
OUT = Path(__file__).parent / "data" / "tree-diameter-problem"


class RNG:
    def __init__(self, seed):
        self.state = seed & 0xFFFFFFFF

    def next(self):
        self.state = (1664525 * self.state + 1013904223) & 0xFFFFFFFF
        return self.state

    def below(self, limit):
        return self.next() % limit


def diameter(n, edges):
    graph = [[] for _ in range(n)]
    for u, v in edges:
        graph[u].append(v)
        graph[v].append(u)

    def bfs(source):
        dist = [-1] * n
        dist[source] = 0
        queue = deque([source])
        farthest = source
        while queue:
            u = queue.popleft()
            if dist[u] > dist[farthest]:
                farthest = u
            for v in graph[u]:
                if dist[v] == -1:
                    dist[v] = dist[u] + 1
                    queue.append(v)
        return farthest, dist

    a, _ = bfs(0)
    b, dist = bfs(a)
    return dist[b]


def main():
    rng = RNG(SEED)
    cases = []

    # Designed edge cases: singleton, tiny chain, long chain, star, balanced tree.
    cases.append((1, []))
    cases.append((2, [(0, 1)]))
    cases.append((1000, [(v - 1, v) for v in range(1, 1000)]))
    cases.append((1000, [(0, v) for v in range(1, 1000)]))
    cases.append((1023, [(v, (v - 1) // 2) for v in range(1, 1023)]))

    for _ in range(20):
        n = 30 + rng.below(171)
        edges = [(rng.below(v), v) for v in range(1, n)]
        cases.append((n, edges))

    OUT.mkdir(parents=True, exist_ok=True)
    input_lines = [str(len(cases))]
    answer_lines = []
    for n, edges in cases:
        input_lines.append(str(n))
        input_lines.extend(f"{u + 1} {v + 1}" for u, v in edges)
        answer_lines.append(str(diameter(n, edges)))

    (OUT / "01.in").write_text("\n".join(input_lines) + "\n")
    (OUT / "01.ans").write_text("\n".join(answer_lines) + "\n")
    print(f"Generated {len(cases)} trees in {OUT}")


if __name__ == "__main__":
    main()
