#!/usr/bin/env python3
"""Generate Euler-phi and Mobius fixtures using independent trial division."""
from pathlib import Path

OUT = Path(__file__).parent / "data" / "phi-mobius-problem"
SEED = 0xF1B0B1


class LCG:
    def __init__(self, seed):
        self.state = seed

    def next(self):
        self.state = (1664525 * self.state + 1013904223) & 0xFFFFFFFF
        return self.state

    def between(self, lo, hi):
        return lo + self.next() % (hi - lo + 1)


def phi_mu(n):
    if n == 1:
        return 1, 1
    phi = n
    x = n
    sign = 1
    p = 2
    while p * p <= x:
        if x % p == 0:
            phi -= phi // p
            exponent = 0
            while x % p == 0:
                x //= p
                exponent += 1
            if exponent > 1:
                sign = 0
            elif sign != 0:
                sign = -sign
        p += 1
    if x > 1:
        phi -= phi // x
        if sign != 0:
            sign = -sign
    return phi, sign


def main():
    rng = LCG(SEED)
    limits = [0, 1, 2, 10, 30, 100, 1000]
    limits.extend(rng.between(0, 3000) for _ in range(100))
    input_lines = [str(len(limits))]
    answers = []
    for n in limits:
        input_lines.append(str(n))
        values = [phi_mu(x) for x in range(1, n + 1)]
        answers.append(" ".join(map(str, [n, *[v[0] for v in values],
                                          *[v[1] for v in values]])))

    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "01.in").write_text("\n".join(input_lines) + "\n", encoding="utf-8")
    (OUT / "01.ans").write_text("\n".join(answers) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
