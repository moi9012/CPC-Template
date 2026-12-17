#!/usr/bin/env python3
"""Deterministic tests for HLD path/subtree add and sum operations."""
from collections import deque
from pathlib import Path

OUT = Path(__file__).parent / "data" / "hld-problem"
state = 0xA11CE2026

def nxt():
    global state
    state = (1664525 * state + 1013904223) & 0xFFFFFFFF
    return state

def below(n):
    return nxt() % n

def path_vertices(graph, source, target):
    parent = [-1] * len(graph)
    parent[source] = source
    queue = deque([source])
    while queue and parent[target] == -1:
        u = queue.popleft()
        for v in graph[u]:
            if parent[v] == -1:
                parent[v] = u
                queue.append(v)
    path = []
    u = target
    while u != source:
        path.append(u)
        u = parent[u]
    path.append(source)
    return path

def subtree_vertices(children, root):
    result = []
    stack = [root]
    while stack:
        u = stack.pop()
        result.append(u)
        stack.extend(children[u])
    return result

def main():
    specs = [
        (1, 20, "random"), (2, 30, "chain"),
        (1000, 500, "chain"), (1000, 500, "star"),
        (1023, 500, "balanced"),
    ]
    specs += [(30 + below(171), 300, "random") for _ in range(20)]

    lines = [str(len(specs))]
    answers = []
    for n, q, shape in specs:
        if shape == "chain":
            edges = [(v - 1, v) for v in range(1, n)]
        elif shape == "star":
            edges = [(0, v) for v in range(1, n)]
        elif shape == "balanced":
            edges = [((v - 1) // 2, v) for v in range(1, n)]
        else:
            edges = [(below(v), v) for v in range(1, n)]

        root = below(n)
        values = [int(nxt() % 2000001) - 1000000 for _ in range(n)]
        graph = [[] for _ in range(n)]
        for u, v in edges:
            graph[u].append(v)
            graph[v].append(u)

        parent = [-1] * n
        parent[root] = root
        order = [root]
        for u in order:
            for v in graph[u]:
                if parent[v] == -1:
                    parent[v] = u
                    order.append(v)
        children = [[] for _ in range(n)]
        for v in range(n):
            if v != root:
                children[parent[v]].append(v)

        lines.append(f"{n} {q} {root + 1}")
        lines.append(" ".join(map(str, values)))
        lines.extend(f"{u + 1} {v + 1}" for u, v in edges)

        for i in range(q):
            op = i % 4 + 1
            u = below(n)
            v = below(n)
            delta = int(nxt() % 2000001) - 1000000
            if op == 1:
                lines.append(f"1 {u + 1} {v + 1} {delta}")
                for x in path_vertices(graph, u, v):
                    values[x] += delta
            elif op == 2:
                lines.append(f"2 {u + 1} {v + 1}")
                answers.append(str(sum(values[x] for x in path_vertices(graph, u, v))))
            elif op == 3:
                lines.append(f"3 {u + 1} {delta}")
                for x in subtree_vertices(children, u):
                    values[x] += delta
            else:
                lines.append(f"4 {u + 1}")
                answers.append(str(sum(values[x] for x in subtree_vertices(children, u))))

    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "01.in").write_text("\n".join(lines) + "\n")
    (OUT / "01.ans").write_text("\n".join(answers) + "\n")
    print(f"Generated {len(specs)} trees and {sum(q for _, q, _ in specs)} operations")

if __name__ == "__main__":
    main()
