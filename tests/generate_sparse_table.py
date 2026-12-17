#!/usr/bin/env python3
"""Generate deterministic Sparse Table min/max problem fixtures.

Usage: python3 tests/generate_sparse_table.py
The generator writes tests/data/sparse-table-problem/01.in and 01.ans.
"""

from pathlib import Path

OUT = Path(__file__).parent / "data" / "sparse-table-problem"
SEED = 0x5A17B1E


class LCG:
    def __init__(self, seed):
        self.state = seed

    def next(self):
        self.state = (1664525 * self.state + 1013904223) & 0xFFFFFFFF
        return self.state

    def between(self, lo, hi):
        return lo + self.next() % (hi - lo + 1)


def main():
    rng = LCG(SEED)
    cases = []
    fixed_sizes = [1, 2, 3, 7, 8, 9, 15, 16, 17, 31, 32, 33, 63, 64, 65]
    for case_id in range(25):
        if case_id < len(fixed_sizes):
            n = fixed_sizes[case_id]
        else:
            n = rng.between(80, 300)
        q = 400 if n >= 80 else max(40, n * 8)

        if case_id == 0:
            a = [-(1 << 63)]
        elif case_id == 1:
            a = [(1 << 63) - 1, -(1 << 63)]
        elif case_id == 2:
            a = [7] * n
        elif case_id == 3:
            a = list(range(n))
        elif case_id == 4:
            a = list(range(n, 0, -1))
        elif case_id == 5:
            a = [-rng.between(1, 10**9) for _ in range(n)]
        else:
            a = [rng.between(-10**9, 10**9) for _ in range(n)]

        queries = []
        for j in range(q):
            if j % 7 == 0:
                l = rng.between(0, n - 1)
                r = l
            elif j % 7 == 1:
                l, r = 0, n - 1
            else:
                l = rng.between(0, n - 1)
                r = rng.between(l, n - 1)
            queries.append((l, r))

        cases.append((a, queries))

    lines = [str(len(cases))]
    answers = []
    for a, queries in cases:
        lines.append(f"{len(a)} {len(queries)}")
        lines.append(" ".join(map(str, a)))
        for l, r in queries:
            lines.append(f"{l + 1} {r + 1}")
            segment = a[l:r + 1]
            answers.append(f"{min(segment)} {max(segment)}")

    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "01.in").write_text("\n".join(lines) + "\n", encoding="utf-8")
    (OUT / "01.ans").write_text("\n".join(answers) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
