#!/usr/bin/env python3
"""Generate deterministic 2-SAT fixtures with exhaustive assignment answers."""
from pathlib import Path

OUT = Path(__file__).parent / "data" / "tarjan-problem"
SEED = 0x7A2A4


class LCG:
    def __init__(self, seed):
        self.state = seed

    def next(self):
        self.state = (1664525 * self.state + 1013904223) & 0xFFFFFFFF
        return self.state

    def between(self, lo, hi):
        return lo + self.next() % (hi - lo + 1)


def satisfiable(n, clauses):
    for mask in range(1 << n):
        if all((((mask >> a) & 1) == va) or (((mask >> b) & 1) == vb)
               for a, va, b, vb in clauses):
            return True
    return False


def main():
    rng = LCG(SEED)
    cases = [
        (1, [(0, 1, 0, 1)]),                         # forced true
        (1, [(0, 1, 0, 1), (0, 0, 0, 0)]),          # contradiction
        (3, [(0, 1, 1, 1), (1, 0, 2, 1), (2, 0, 0, 1)]),
        (4, []),                                     # no constraints
    ]
    for _ in range(100):
        n = rng.between(1, 9)
        m = rng.between(0, 25)
        clauses = []
        for _ in range(m):
            a = rng.between(0, n - 1)
            b = rng.between(0, n - 1)
            va = rng.between(0, 1)
            vb = rng.between(0, 1)
            clauses.append((a, va, b, vb))
        cases.append((n, clauses))

    input_lines = [str(len(cases))]
    answers = []
    for n, clauses in cases:
        input_lines.append(f"{n} {len(clauses)}")
        input_lines.extend(f"{a + 1} {va} {b + 1} {vb}"
                           for a, va, b, vb in clauses)
        answers.append("POSSIBLE" if satisfiable(n, clauses) else "IMPOSSIBLE")

    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "01.in").write_text("\n".join(input_lines) + "\n", encoding="utf-8")
    (OUT / "01.ans").write_text("\n".join(answers) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
