#!/usr/bin/env python3
"""Generate deterministic linear-sieve fixtures with trial-division answers."""
from pathlib import Path

OUT = Path(__file__).parent / "data" / "prime-sieve-problem"
SEED = 0x51E7E


class LCG:
    def __init__(self, seed):
        self.state = seed

    def next(self):
        self.state = (1664525 * self.state + 1013904223) & 0xFFFFFFFF
        return self.state

    def between(self, lo, hi):
        return lo + self.next() % (hi - lo + 1)


def primes_up_to(n):
    result = []
    for x in range(2, n + 1):
        prime = True
        d = 2
        while d * d <= x:
            if x % d == 0:
                prime = False
                break
            d += 1
        if prime:
            result.append(x)
    return result


def main():
    rng = LCG(SEED)
    limits = [0, 1, 2, 3, 4, 10, 100, 1000]
    limits.extend(rng.between(0, 20000) for _ in range(100))
    input_lines = [str(len(limits))]
    answers = []
    for n in limits:
        input_lines.append(str(n))
        primes = primes_up_to(n)
        answers.append(" ".join(map(str, [len(primes), *primes])))

    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "01.in").write_text("\n".join(input_lines) + "\n", encoding="utf-8")
    (OUT / "01.ans").write_text("\n".join(answers) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
