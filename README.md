![C++ Compile Check](https://github.com/moi9012/CPC-Template/actions/workflows/cpp-check.yml/badge.svg)
[![Library Test](https://github.com/moi9012/CPC-Template/actions/workflows/cpc-library.yml/badge.svg)](https://github.com/moi9012/CPC-Template/actions/workflows/cpc-library.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

A reusable, header-only **C++17 Competitive Programming Library** and algorithm template collection.

> **Status: CPCL 4.0 is under development**
>
> Version 3.1 remains the latest stable release. The `cpc-4.0` branch is building a reusable header-only library with direct `#include <CPCL/...>` usage and CMake integration. Existing standalone algorithm templates are preserved during migration.

## CPCL 4.0

- Header-only C++17 library, namespace `CPCL`, public headers under `include/CPCL/`.
- CMake target `CPCL::CPCL`; supports direct include, subdirectory integration, and installation.
- Current data structures: DSU, Fenwick Tree (BIT), Segment Tree, Sparse Table, and Lazy Segment Tree.
- Current graph algorithms: Dijkstra, Dinic maximum flow, MCMF, Tarjan SCC, and TwoSAT.
- Current tree algorithms: LCA, Tree Diameter, Euler Tour, and Heavy-Light Decomposition.
- Current mathematics algorithms: Linear Sieve, Euler's Totient Function, Mobius Function, GCD, exgcd, floor_sum, modular exponentiation, and modular inverses.
- `submissions/` contains standalone OJ-ready source files with no CPCL installation dependency.

## Repository Structure

| Directory | Description |
|---|---|
| `include/CPCL/` | Reusable CPCL headers |
| `submissions/` | Standalone single-file OJ submissions |
| `tests/` | Unit tests, problem drivers, comparator, regression data |
| `docs/` | Design notes and classic problem explanations |
| `01-Data-Structure/` | Original data-structure templates |
| `02-Tree/` | Tree algorithms |
| `03-Graph-Theory/` | Graph algorithms |
| `04-DP/` | Dynamic programming |
| `05-Mathematics/` | Mathematical algorithms |
| `06-String/` | String algorithms |
| `07-Game-Theory/` | Game theory |
| `08-Geometry/` | Computational geometry |
| `09-Tools/` | Utilities |

## Quick Start

```bash
git clone https://github.com/moi9012/CPC-Template.git
cd CPC-Template
g++ -std=c++17 -O2 -I./include main.cpp -o main
```

```cpp
#include <CPCL/DS/SegmentTree.hpp>
int main() {
    CPCL::SegmentTree<long long> st(std::vector<long long>{4, 2, 7});
    st.set(0, 9);
    return st.query(0, 3) == 2 ? 0 : 1;
}
```

### CMake integration

```cmake
add_subdirectory(path/to/CPC-Template)
target_link_libraries(your_target PRIVATE CPCL::CPCL)
```

Install with `cmake -S . -B build -DCMAKE_INSTALL_PREFIX=/your/prefix`, then `cmake --build build && cmake --install build`. Consumers use `find_package(CPCL CONFIG REQUIRED)` and link `CPCL::CPCL`.

### Online judge

Submit a standalone source file, for example:

```bash
g++ -std=c++17 -O2 submissions/segment-tree-dynamic-range-minimum.cpp -o solution
```

No CPCL installation or `-Iinclude` option is required. Test-only file redirection is enabled only by `CPCL_FILE_IO`; normal OJ builds use stdin/stdout.

### Build and test

```bash
cmake -S . -B build -DCPCL_BUILD_TESTS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

**License:** [MIT](LICENSE).
