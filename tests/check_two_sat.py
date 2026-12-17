#!/usr/bin/env python3
"""Validate a standalone 2-SAT solution without requiring a canonical assignment."""
import sys
from pathlib import Path
import subprocess


def main():
    if len(sys.argv) != 4:
        raise SystemExit("usage: check_two_sat.py EXECUTABLE INPUT ANSWER")
    executable, input_path, answer_path = sys.argv[1:]
    input_text = Path(input_path).read_text(encoding="utf-8")
    expected = Path(answer_path).read_text(encoding="utf-8").split()
    result = subprocess.run([executable], input=input_text, text=True,
                            capture_output=True, timeout=5)
    if result.returncode != 0:
        raise SystemExit(f"solution exited with code {result.returncode}: {result.stderr}")
    tokens = iter(result.stdout.split())
    data = iter(input_text.split())
    tests = int(next(data))
    for case in range(tests):
        n, m = int(next(data)), int(next(data))
        clauses = []
        for _ in range(m):
            a, va, b, vb = int(next(data)) - 1, int(next(data)), int(next(data)) - 1, int(next(data))
            clauses.append((a, va, b, vb))
        status = next(tokens, None)
        if status != expected[case]:
            raise SystemExit(f"case {case + 1}: expected {expected[case]}, got {status}")
        if status == "POSSIBLE":
            assignment = []
            for _ in range(n):
                token = next(tokens, None)
                if token not in ("0", "1"):
                    raise SystemExit(f"case {case + 1}: malformed assignment")
                assignment.append(int(token))
            for a, va, b, vb in clauses:
                if assignment[a] != va and assignment[b] != vb:
                    raise SystemExit(f"case {case + 1}: invalid assignment")
        elif status != "IMPOSSIBLE":
            raise SystemExit(f"case {case + 1}: invalid status {status}")
    if next(tokens, None) is not None:
        raise SystemExit("unexpected trailing output")
    print(f"Validated {tests} 2-SAT cases.")


if __name__ == "__main__":
    main()
