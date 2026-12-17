#!/usr/bin/env python3
"""Generate modular power and inverse fixtures with Python's pow oracle."""
from pathlib import Path

OUT = Path(__file__).parent / "data" / "modular-arithmetic-problem"
SEED = 0xA11CE
PRIMES = [2, 3, 5, 7, 11, 97, 1009, 10007, 1000003]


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
    operations = [(1, 2, 10, 1000), (1, 0, 0, 7),
                  (2, 3, 7), (3, 6, 7)]
    for _ in range(300):
        p = PRIMES[rng.between(0, len(PRIMES) - 1)]
        typ = rng.between(1, 3)
        if typ == 1:
            operations.append((1, rng.between(0, 10**9),
                               rng.between(0, 1000), p))
        elif typ == 2:
            operations.append((2, rng.between(1, p - 1), p))
        else:
            operations.append((3, rng.between(1, min(1000, p - 1)), p))

    input_lines = [str(len(operations))]
    answers = []
    for op in operations:
        input_lines.append(" ".join(map(str, op)))
        if op[0] == 1:
            _, a, b, p = op
            answers.append(str(pow(a, b, p)))
        elif op[0] == 2:
            _, a, p = op
            answers.append(str(pow(a, p - 2, p)))
        else:
            _, n, p = op
            answers.append(" ".join(str(pow(i, p - 2, p))
                                    for i in range(1, n + 1)))

    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "01.in").write_text("\n".join(input_lines) + "\n", encoding="utf-8")
    (OUT / "01.ans").write_text("\n".join(answers) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
