# CPCL Algorithm Test Standard

Every algorithm template with a well-defined input/output problem has a standalone problem driver and a checked-in regression suite.

Each case is a pair: `NAME.in` is input, `NAME.ans` is expected output, and the driver writes `NAME.out`. The Python comparator runs each case independently in a temporary directory and reports the exact case name on wrong answer, runtime error, missing output, or timeout.

## File I/O and OJ compatibility

Keep algorithm code independent of file I/O. Test-only redirection belongs in `main` and is enabled by the `CPCL_FILE_IO` compile definition. On an online judge, compile without this definition: the program uses standard input/output. Library headers never redirect streams.

## Time limits and data policy

Default timeout is 1 second; data-structure suites may use 2 seconds. A mature suite contains 20–100 cases, approximately half designed and half deterministic random. Include boundary sizes, adversarial patterns, overflow-sensitive values, and fixed seeds. Expected answers must be independently generated or verified. Public statements are task references; local regression data must not be misrepresented as official judge data.

| Module | Reference problem | Cases | Designed / random | Timeout |
|---|---|---:|---:|---:|
| DSU | [CSES 1676 — Road Construction](https://cses.fi/problemset/task/1676/) | 25 | 15 / 10 | 2 s |
| BIT | [CSES 1648 — Dynamic Range Sum Queries](https://cses.fi/problemset/task/1648/) | 25 | 15 / 10 | 2 s |

The BIT suite also contains a small number of signed-value extension cases outside the original CSES input bounds to verify the generic header's behavior.
