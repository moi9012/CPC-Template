#!/usr/bin/env python3
"""Generate Euclidean algorithm fixtures using Python's gcd and direct sums."""
from math import gcd
from pathlib import Path

OUT = Path(__file__).parent / "data" / "euclid-problem"
SEED = 0xE0C11D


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
    operations = [
        (1, 12, 18), (1, 0, 0), (2, 12, 18), (2, 0, 17),
        (3, 4, 2, 3, 5), (3, 10, 0, 7, 3),
    ]
    for _ in range(300):
        typ = rng.between(1, 3)
        if typ in (1, 2):
            operations.append((typ, rng.between(0, 10**9), rng.between(0, 10**9)))
        else:
            operations.append((3, rng.between(0, 50), rng.between(0, 100),
                               rng.between(0, 100), rng.between(1, 30)))

    input_lines = [str(len(operations))]
    answers = []
    for op in operations:
        input_lines.append(" ".join(map(str, op)))
        if op[0] in (1, 2):
            answers.append(str(gcd(op[1], op[2])))
        else:
            _, n, a, b, c = op
            answers.append(str(sum((a * i + b) // c for i in range(n + 1))))

    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "01.in").write_text("\n".join(input_lines) + "\n", encoding="utf-8")
    (OUT / "01.ans").write_text("\n".join(answers) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
