#!/usr/bin/env python3
"""Run a program against every .in/.out pair in a test-data directory."""

import argparse
import difflib
import subprocess
import sys
from pathlib import Path


def normalize(text: str) -> str:
    # Ignore differences in spaces and line endings, but preserve token order.
    return " ".join(text.split())


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Compare a program's output with expected .out files."
    )
    parser.add_argument("program", help="Path to the compiled executable")
    parser.add_argument(
        "--data",
        default=Path(__file__).parent / "data",
        type=Path,
        help="Directory containing matching .in and .out files",
    )
    args = parser.parse_args()

    executable = Path(args.program).resolve()
    if not executable.is_file():
        print(f"[ERROR] executable not found: {executable}", file=sys.stderr)
        return 2

    input_files = sorted(args.data.rglob("*.in"))
    if not input_files:
        print(f"[ERROR] no .in files found in: {args.data}", file=sys.stderr)
        return 2

    failed = 0
    for input_file in input_files:
        output_file = input_file.with_suffix(".out")
        if not output_file.is_file():
            print(f"[ERROR] missing answer file: {output_file}")
            failed += 1
            continue

        try:
            result = subprocess.run(
                [str(executable)],
                input=input_file.read_text(encoding="utf-8"),
                text=True,
                capture_output=True,
                timeout=5,
                check=False,
            )
        except subprocess.TimeoutExpired:
            print(f"[TLE] {input_file.relative_to(args.data)}")
            failed += 1
            continue

        if result.returncode != 0:
            print(
                f"[RUNTIME ERROR] {input_file.relative_to(args.data)} "
                f"(exit code {result.returncode})"
            )
            if result.stderr:
                print(result.stderr, end="" if result.stderr.endswith("\n") else "\n")
            failed += 1
            continue

        expected = output_file.read_text(encoding="utf-8")
        if normalize(result.stdout) == normalize(expected):
            print(f"[PASS] {input_file.relative_to(args.data)}")
        else:
            print(f"[FAIL] {input_file.relative_to(args.data)}")
            diff = difflib.unified_diff(
                expected.splitlines(),
                result.stdout.splitlines(),
                fromfile="expected",
                tofile="actual",
                lineterm="",
            )
            print("\n".join(diff))
            failed += 1

    passed = len(input_files) - failed
    print(f"\nResult: {passed}/{len(input_files)} tests passed.")
    return 1 if failed else 0


if __name__ == "__main__":
    raise SystemExit(main())
