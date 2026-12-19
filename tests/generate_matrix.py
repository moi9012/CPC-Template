#!/usr/bin/env python3
"""Regenerate matrix fixtures with a small, independent Python oracle."""

from pathlib import Path
import random

DATA = Path(__file__).parent / "data" / "matrix-problem"


def multiply(a, b, mod):
    return [[sum(a[i][x] * b[x][j] for x in range(len(b))) % mod
             for j in range(len(b[0]))] for i in range(len(a))]


def power(a, exponent, mod):
    n = len(a)
    result = [[int(i == j) % mod for j in range(n)] for i in range(n)]
    while exponent:
        if exponent & 1:
            result = multiply(result, a, mod)
        a = multiply(a, a, mod)
        exponent //= 2
    return result


def answers(cases):
    output = []
    for case in cases:
        typ = case[0]
        if typ == 1:
            _, a, b, mod = case
            result = multiply(a, b, mod)
        else:
            _, a, exponent, mod = case
            result = power(a, exponent, mod)
        output.extend(" ".join(map(str, row)) for row in result)
    return "\n".join(output) + "\n"


def encode(cases):
    lines = [str(len(cases))]
    for case in cases:
        if case[0] == 1:
            _, a, b, mod = case
            lines.append(f"1 {len(a)} {len(a[0])} {len(b[0])} {mod}")
            lines.extend(" ".join(map(str, row)) for row in a)
            lines.extend(" ".join(map(str, row)) for row in b)
        else:
            _, a, exponent, mod = case
            lines.append(f"2 {len(a)} {exponent} {mod}")
            lines.extend(" ".join(map(str, row)) for row in a)
    return "\n".join(lines) + "\n"


def make_cases(seed, count):
    rng = random.Random(seed)
    cases = []
    for i in range(count):
        mod = rng.choice([1, 2, 7, 97, 1000000007])
        n = rng.randint(1, 4)
        if i % 2 == 0:
            m, k = rng.randint(1, 4), rng.randint(1, 4)
            a = [[rng.randrange(mod + 3) for _ in range(m)] for _ in range(n)]
            b = [[rng.randrange(mod + 3) for _ in range(k)] for _ in range(m)]
            cases.append((1, a, b, mod))
        else:
            exponent = rng.randint(0, 12)
            a = [[rng.randrange(mod + 3) for _ in range(n)] for _ in range(n)]
            cases.append((2, a, exponent, mod))
    return cases


def main():
    hand = [
        (1, [[6]], [[5]], 7),
        (1, [[1, 2, 3], [4, 5, 6]], [[1, 0], [0, 1], [2, 2]], 11),
        (2, [[1, 2], [3, 4]], 0, 1),
        (2, [[7, 7], [7, 7]], 3, 5),
        (2, [[2, 0], [0, 3]], 5, 11),
    ]
    for index in range(1, 5):
        cases = hand if index == 1 else make_cases(0x4D4154 + index, 12)
        input_file = DATA / f"hand{index:02d}.in"
        input_file.write_text(encode(cases), encoding="utf-8")
        input_file.with_suffix(".ans").write_text(answers(cases), encoding="utf-8")
    for index in range(1, 17):
        cases = make_cases(0xC0C100 + index, 19)
        input_file = DATA / f"random{index:02d}.in"
        input_file.write_text(encode(cases), encoding="utf-8")
        input_file.with_suffix(".ans").write_text(answers(cases), encoding="utf-8")


if __name__ == "__main__":
    main()
