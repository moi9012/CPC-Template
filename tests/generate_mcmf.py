#!/usr/bin/env python3
"""Generate deterministic MCMF tests; answers use exhaustive flow enumeration."""
from itertools import product
from pathlib import Path

OUT = Path(__file__).parent / "data" / "mcmf-problem"
SEED = 0x4D434D46


class LCG:
    def __init__(self, seed):
        self.state = seed

    def next(self):
        self.state = (1664525 * self.state + 1013904223) & 0xFFFFFFFF
        return self.state

    def between(self, lo, hi):
        return lo + self.next() % (hi - lo + 1)


def brute(n, edges):
    best_flow = -1
    best_cost = None
    best_variable_cost = None
    for flows in product(*(range(cap + 1) for _, _, cap, _ in edges)):
        balance = [0] * n
        cost = 0
        for (u, v, cap, edge_cost), flow in zip(edges, flows):
            balance[u] -= flow
            balance[v] += flow
            cost += flow * edge_cost
        if any(balance[v] for v in range(1, n - 1)):
            continue
        flow = -balance[0]
        if flow < 0 or balance[-1] != flow:
            continue
        best_variable_cost = cost if best_variable_cost is None else min(best_variable_cost, cost)
        if flow > best_flow or (flow == best_flow and (best_cost is None or cost < best_cost)):
            best_flow, best_cost = flow, cost
    return best_flow, best_cost, 0 if best_variable_cost is None else best_variable_cost


def main():
    rng = LCG(SEED)
    cases = [
        (4, 0, 3, 0, [(0, 1, 2, 1), (0, 2, 1, 2), (1, 2, 1, 0),
                      (1, 3, 1, 3), (2, 3, 2, 1)]),
        (3, 0, 2, 1, [(0, 1, 1, -5), (1, 2, 1, 2), (0, 2, 1, 0)]),
        (2, 0, 1, 0, []),
    ]
    for i in range(100):
        n = rng.between(2, 6)
        m = rng.between(0, 8)
        edges = []
        for _ in range(m):
            u = rng.between(0, n - 2)
            v = rng.between(u + 1, n - 1)
            cap = rng.between(0, 2)
            cost = rng.between(-5, 8)
            edges.append((u, v, cap, cost))
        mode = i % 2
        cases.append((n, 0, n - 1, mode, edges))

    input_lines = [str(len(cases))]
    answers = []
    for n, s, t, mode, edges in cases:
        input_lines.append(f"{n} {len(edges)} {s + 1} {t + 1} {mode}")
        input_lines.extend(f"{u + 1} {v + 1} {cap} {cost}" for u, v, cap, cost in edges)
        flow, cost, variable_cost = brute(n, edges)
        answers.append(f"{flow} {cost}" if mode == 0 else str(variable_cost))

    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "01.in").write_text("\n".join(input_lines) + "\n", encoding="utf-8")
    (OUT / "01.ans").write_text("\n".join(answers) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
