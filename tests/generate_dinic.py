#!/usr/bin/env python3
"""Generate deterministic Dinic max-flow tests with exhaustive min-cut answers."""
from pathlib import Path

OUT = Path(__file__).parent / "data" / "dinic-problem"
SEED = 0xD1A1C


class LCG:
    def __init__(self, seed):
        self.state = seed

    def next(self):
        self.state = (1664525 * self.state + 1013904223) & 0xFFFFFFFF
        return self.state

    def between(self, lo, hi):
        return lo + self.next() % (hi - lo + 1)


def min_cut(n, s, t, edges):
    best = None
    for mask in range(1 << n):
        if not (mask >> s & 1) or (mask >> t & 1):
            continue
        value = 0
        for typ, u, v, cap in edges:
            if (mask >> u & 1) and not (mask >> v & 1):
                value += cap
            if typ == 1 and (mask >> v & 1) and not (mask >> u & 1):
                value += cap
        best = value if best is None else min(best, value)
    return best


def main():
    rng = LCG(SEED)
    cases = [
        (6, 0, 5, [(0, 0, 1, 16), (0, 0, 2, 13), (0, 1, 2, 10),
                   (0, 1, 3, 12), (0, 2, 1, 4), (0, 2, 4, 14),
                   (0, 3, 2, 9), (0, 3, 5, 20), (0, 4, 3, 7),
                   (0, 4, 5, 4)]),
        (3, 0, 2, [(1, 0, 1, 5), (1, 1, 2, 3), (1, 0, 2, 4)]),
        (4, 0, 3, [(0, 0, 1, 3), (0, 0, 2, 2),
                   (0, 1, 3, 2), (0, 2, 3, 5)]),
        (5, 0, 4, []),
    ]
    for _ in range(100):
        n = rng.between(2, 9)
        m = rng.between(0, 24)
        edges = []
        for _ in range(m):
            u = rng.between(0, n - 1)
            v = rng.between(0, n - 1)
            if u == v:
                continue
            typ = rng.between(0, 1) if rng.between(0, 3) == 0 else 0
            cap = rng.between(0, 30)
            edges.append((typ, u, v, cap))
        cases.append((n, 0, n - 1, edges))

    input_lines = [str(len(cases))]
    answer_lines = []
    for n, s, t, edges in cases:
        input_lines.append(f"{n} {len(edges)} {s + 1} {t + 1}")
        input_lines.extend(
            f"{typ} {u + 1} {v + 1} {cap}" for typ, u, v, cap in edges
        )
        answer_lines.append(str(min_cut(n, s, t, edges)))

    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "01.in").write_text("\n".join(input_lines) + "\n", encoding="utf-8")
    (OUT / "01.ans").write_text("\n".join(answer_lines) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
