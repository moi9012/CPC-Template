![C++ Compile Check](https://github.com/moi9012/CPC-Template/actions/workflows/cpp-check.yml/badge.svg)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

A reusable, header-only **C++17 Competitive Programming Library** and algorithm template collection.

> **Status: CPCL 4.0 is under development**
>
> Version 3.1 remains the latest stable release. The `cpc-4.0` branch is building a reusable header-only library with direct `#include <CPCL/...>` usage and CMake integration. Existing standalone algorithm templates are being preserved during the migration.

## CPCL 4.0

- Header-only C++17 library, namespace `CPCL`, public headers under `include/CPCL/`.
- CMake target `CPCL::CPCL`; supports direct include, subdirectory integration, and installation.
- Existing numbered `.cpp` templates remain available.
- `submissions/` contains standalone OJ-ready source files that do not require installing or downloading CPCL.

## Repository Structure

| Directory | Description |
|---|---|
| `include/CPCL/` | Reusable CPCL headers |
| `submissions/` | Standalone single-file OJ submissions |
| `tests/` | Unit tests, problem drivers, comparator, and regression data |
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

Clone the repository and include the `include/` directory:

```bash
git clone https://github.com/moi9012/CPC-Template.git
cd CPC-Template
g++ -std=c++17 -O2 -I./include main.cpp -o main
```

```cpp
#include <CPCL/DS/BIT.hpp>
int main() {
    CPCL::BIT<long long> bit(10);
    bit.add(3, 7);
    return bit.range_sum(0, 10) == 7 ? 0 : 1;
}
```

### CMake integration

```cmake
add_subdirectory(path/to/CPC-Template)
target_link_libraries(your_target PRIVATE CPCL::CPCL)
```

### Install and use

```bash
cmake -S . -B build -DCMAKE_INSTALL_PREFIX=/your/prefix
cmake --build build
cmake --install build
```

Consumer project:

```cmake
find_package(CPCL CONFIG REQUIRED)
target_link_libraries(your_target PRIVATE CPCL::CPCL)
```

### Online judge

If the OJ accepts only one source file, submit a standalone file from `submissions/`, for example:

```bash
g++ -std=c++17 -O2 submissions/bit-dynamic-range-sum.cpp -o solution
```

No CPCL installation or `-Iinclude` option is required. Test-only file redirection is enabled only by the `CPCL_FILE_IO` macro; normal OJ compilation uses stdin/stdout.

### Build and test

```bash
cmake -S . -B build -DCPCL_BUILD_TESTS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Releases

See [GitHub Releases](https://github.com/moi9012/CPC-Template/releases) for source archives and checksums.

**License:** [MIT](LICENSE).
