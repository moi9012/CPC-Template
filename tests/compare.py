#!/usr/bin/env python3
"""Run one solution against every .in/.ans pair; each run writes <case>.out."""

import argparse
import difflib
import math
import resource
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path


def tokens_equal(expected: list[str], actual: list[str], float_tolerance: float | None = None) -> bool:
    if len(expected) != len(actual):
        return False
    for lhs, rhs in zip(expected, actual):
        if lhs == rhs:
            continue
        # The answer token determines its type: decimal/scientific answers are
        # floats; integer answers (including status codes) must match exactly.
        if float_tolerance is not None and any(ch in lhs for ch in ".eE"):
            try:
                x, y = float(lhs), float(rhs)
            except ValueError:
                return False
            if not (math.isfinite(x) and math.isfinite(y)) or abs(x - y) > float_tolerance:
                return False
        else:
            return False
    return True


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("program", help="Compiled test solution")
    parser.add_argument("--data", type=Path, required=True)
    parser.add_argument("--timeout", type=float, default=1.0,
                        help="Time limit for each test case, in seconds")
    parser.add_argument("--memory", type=int, default=256,
                        help="Memory limit for each test case, in MiB (default: 256)")
    parser.add_argument("--float-tolerance", type=float, default=None,
                        help="Absolute tolerance for decimal/scientific output tokens")
    args = parser.parse_args()

    executable = Path(args.program).resolve()
    if not executable.is_file():
        print(f"[ERROR] executable not found: {executable}", file=sys.stderr)
        return 2

    cases = sorted(args.data.glob("*.in"))
    if not cases:
        print(f"[ERROR] no .in files in {args.data}", file=sys.stderr)
        return 2

    memory_limit = args.memory * 1024 * 1024

    def set_memory_limit() -> None:
        resource.setrlimit(resource.RLIMIT_AS, (memory_limit, memory_limit))

    passed = failed = 0
    for input_file in cases:
        case = input_file.stem
        answer_file = input_file.with_suffix(".ans")
        if not answer_file.is_file():
            print(f"[ERROR] {case}: missing {answer_file.name}")
            failed += 1
            continue

        with tempfile.TemporaryDirectory(prefix=f"cpcl-{case}-") as tmp:
            work = Path(tmp)
            shutil.copyfile(input_file, work / input_file.name)
            shutil.copyfile(answer_file, work / answer_file.name)
            try:
                proc = subprocess.run(
                    [str(executable), case],
                    cwd=work,
                    stdout=subprocess.PIPE,
                    stderr=subprocess.PIPE,
                    text=True,
                    timeout=args.timeout,
                    check=False,
                    # macOS does not support RLIMIT_AS; the per-case timeout
                    # still applies there, while Linux CI keeps the memory cap.
                    preexec_fn=set_memory_limit if sys.platform != "darwin" else None,
                )
            except subprocess.TimeoutExpired:
                print(f"[TLE] {case}: exceeded {args.timeout:.2f}s")
                failed += 1
                continue

            if proc.returncode != 0:
                print(f"[RUNTIME ERROR] {case}: exit code {proc.returncode}")
                if proc.stderr:
                    print(proc.stderr, end="" if proc.stderr.endswith("\n") else "\n")
                failed += 1
                continue

            actual_file = work / f"{case}.out"
            if not actual_file.is_file():
                print(f"[ERROR] {case}: program did not create {case}.out")
                failed += 1
                continue

            expected = answer_file.read_text(encoding="utf-8").split()
            actual = actual_file.read_text(encoding="utf-8").split()
            if tokens_equal(expected, actual, args.float_tolerance):
                print(f"[PASS] {case}")
                passed += 1
            else:
                print(f"[WRONG ANSWER] {case}")
                diff = difflib.unified_diff(
                    expected, actual, fromfile=f"{case}.ans",
                    tofile=f"{case}.out", lineterm=""
                )
                print("\n".join(diff))
                failed += 1

    print(f"\nSummary: {passed} passed, {failed} failed, {len(cases)} total.")
    return 0 if failed == 0 else 1


if __name__ == "__main__":
    raise SystemExit(main())
