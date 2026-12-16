![C++ Compile Check](https://github.com/moi9012/CPC-Template/actions/workflows/cpp-check.yml/badge.svg)

# CPC-Template

A modern **C++23 Competitive Programming Library** for algorithm learning, competitive programming, and knowledge sharing.

## Features

- **Modern C++23**: Use modern C++ features and conventions.
- **Modular Design**: Algorithms and data structures are organized into independent files.
- **Easy to Reuse**: Header-only implementations where appropriate.
- **Well Organized**: Categorized by algorithm topics for quick navigation.
- **Comprehensive Templates**: Includes both specialized implementations and general-purpose templates.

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
git clone git@github.com:moi9012/CPC-Template.git
cd CPC-Template
```

Browse the corresponding category and include the required header files in your solution.

## Compilation

The project uses **C++23**.

Compile your solution with:

```bash
g++ -std=c++23 -O2 -Wall -Wextra main.cpp -o main
```

## Coding Style

- Prefer clear and readable implementations.
- Use modern C++23 features where appropriate.
- Keep independent algorithms modular.
- Use `.hpp` for reusable header implementations.
- Keep comprehensive templates available for contest use.

## Goals

This repository serves three purposes:

1. **Competitive Programming** — Reusable templates for programming contests.
2. **Algorithm Learning** — A structured collection of algorithms and data structures.
3. **Knowledge Sharing** — An organized and maintainable reference for the community.

---

**License:** See [LICENSE](LICENSE) if available.
