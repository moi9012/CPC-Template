# CPCL Algorithm Test Standard

Every algorithm template that has a well-defined input/output problem should have a standalone problem driver and a checked-in regression suite.

## Test case layout

Each case is a pair:

- `NAME.in`: input for one test.
- `NAME.ans`: trusted expected output.
- The solution driver writes `NAME.out`.

The Python comparator runs every `.in` independently in a temporary directory, checks its matching `.ans`, and reports the exact case name on wrong answer, runtime error, missing output, or timeout.

## File I/O and OJ compatibility

Keep algorithm code independent of file I/O. The test-only file redirection belongs in `main` and is enabled by the `CPCL_FILE_IO` compile definition:

```cpp
int main(int argc, char** argv) {
#ifdef CPCL_FILE_IO
    const std::string name = argv[1];
    freopen((name + ".in").c_str(), "r", stdin);
    freopen((name + ".out").c_str(), "w", stdout);
#endif
    // The normal solution follows.
}
```

On an online judge, compile without `CPCL_FILE_IO`: the program uses standard input and standard output. The algorithm/header implementation does not need to change.

## Time limits

The comparator applies a per-case wall-clock timeout. Default: 1 second. Data-structure suites may explicitly use 2 seconds. A timeout is reported as TLE with the case name.

## Dataset design policy

A mature suite should contain 20–100 cases per problem, normally split approximately evenly between carefully designed cases and deterministic random cases. Include:

- minimum and maximum constraints;
- empty, singleton, duplicate, disconnected, and degenerate structures where legal;
- adversarial shapes that expose common incorrect implementations;
- integer-boundary and overflow-sensitive values where the algorithm uses numeric arithmetic;
- fixed random seeds so failures are reproducible.

Expected answers must be generated or independently verified by a simple reference implementation, not copied from the implementation under test. A test-data source/problem reference must be documented per problem. Public problem statements are references for the task specification; locally generated regression data must not be misrepresented as official judge data.

## Current pilot: Disjoint Set Union

The DSU driver follows the connected-components / largest-component task from [CSES Road Construction (1676)](https://cses.fi/problemset/task/1676). The checked-in cases are independently constructed for CPCL; they are not claimed to be the official CSES judge files.

The current suite contains 25 cases: 15 hand-designed edge/performance cases and 10 deterministic random cases. The DSU time budget is 2 seconds per case. The unit tests additionally include weighted-potential values above the signed 32-bit range.
