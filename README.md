![C++ Compile Check](https://github.com/moi9012/CPC-Template/actions/workflows/cpp-check.yml/badge.svg)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

A reusable, header-only **C++17 Competitive Programming Library** and algorithm template collection.

> **Status: CPCL 4.0 is under development**
>
> Version 3.1 remains the latest stable release. The `cpc-4.0` branch is building a
> reusable header-only library with direct `#include <CPCL/...>` usage and CMake integration.
> Existing standalone algorithm templates are being preserved during the migration.

## Versions

- **Stable:** 3.1
- **Development:** 4.0 (minimum C++ standard: C++17)

## CPCL 4.0 goals

- **Header-only:** Include individual modules directly, without compiling a separate library.
- **C++17:** C++17 is the minimum supported language standard.
- **Modular API:** Public headers use the `CPCL` namespace and explicit dependencies.
- **CMake integration:** Provides the `CPCL::CPCL` interface target and installable headers.
- **Learning-friendly:** The existing numbered `.cpp` template directories remain available.


## Repository Structure

| Directory | Description |
|---|---|
| `00-Base/` | Basic utilities and fundamental templates |
| `01-Data-Structure/` | Data structures |
| `02-Tree/` | Tree algorithms |
| `03-Graph-Theory/` | Graph algorithms |
| `04-DP/` | Dynamic programming |
| `05-Mathematics/` | Mathematical algorithms |
| `06-String/` | String algorithms |
| `07-Game-Theory/` | Game theory |
| `08-Geometry/` | Computational geometry |
| `09-Tools/` | General tools and auxiliary utilities |
| `docs/` | Documentation and algorithm notes |

## Quick Start

Clone the repository:

```bash
git clone https://github.com/moi9012/CPC-Template.git
cd CPC-Template
```

### Direct include

Add the repository's `include/` directory to your compiler search path:

```bash
g++ -std=c++17 -O2 -I./include main.cpp -o main
```

Then include a module in your source file:

```cpp
#include <CPCL/DS/DSU.hpp>

int main() {
    CPCL::DSU dsu(10);
    dsu.unite(0, 1);
    return dsu.connected(0, 1) ? 0 : 1;
}
```

### CMake subdirectory integration

```cmake
add_subdirectory(path/to/CPC-Template)
target_link_libraries(your_target PRIVATE CPCL::CPCL)
```

### Install and use from another CMake project

Install CPCL:

```bash
cmake -S . -B build -DCMAKE_INSTALL_PREFIX=/your/prefix
cmake --build build
cmake --install build
```

In the consuming project:

```cmake
find_package(CPCL CONFIG REQUIRED)
target_link_libraries(your_target PRIVATE CPCL::CPCL)
```

If needed, set `CMAKE_PREFIX_PATH` to the installation prefix.

### Build and run tests

```bash
cmake -S . -B build -DCPCL_BUILD_TESTS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Download a Release Package

Pre-built source archives are published on the [GitHub Releases](https://github.com/moi9012/CPC-Template/releases) page.

Each version provides:

- **ZIP archive** — convenient for Windows and general use.
- **TAR.GZ archive** — convenient for Linux and macOS.
- **SHA256SUMS** — checksums for verifying downloaded archives.

To download the latest stable package, visit [Latest Release](https://github.com/moi9012/CPC-Template/releases/latest).

To create a new release, push a semantic version tag (for example, `v1.2.3`):

```bash
git tag v1.2.3
git push origin v1.2.3
```

GitHub Actions will automatically package the tracked files at that tag and attach the archives and checksum file to the corresponding GitHub Release. Tags containing a hyphen (such as `v1.2.3-rc.1`) are published as prereleases.

## Compilation

The project uses **C++17**.

Compile your solution with:

```bash
g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o main
```

## Coding Style

- Prefer clear and readable implementations.
- Use modern C++17 features where appropriate.
- Keep independent algorithms modular.
- Use `.hpp` for reusable header implementations.
- Keep comprehensive templates available for contest use.

## Goals

This repository serves three purposes:

1. **Competitive Programming** — Reusable templates for programming contests.
2. **Algorithm Learning** — A structured collection of algorithms and data structures.
3. **Knowledge Sharing** — An organized and maintainable reference for the community.

---

**License:** This project is licensed under the [MIT License](LICENSE).
