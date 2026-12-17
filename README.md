![C++ Compile Check](https://github.com/moi9012/CPC-Template/actions/workflows/cpp-check.yml/badge.svg)
[![Library Test](https://github.com/moi9012/CPC-Template/actions/workflows/cpc-library.yml/badge.svg?branch=cpc-4.0)](https://github.com/moi9012/CPC-Template/actions/workflows/cpc-library.yml?query=branch%3Acpc-4.0)
![Project Status](https://img.shields.io/badge/Project%20Status-In%20Construction-orange)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

A C++ Competitive Programming Template.

> **Status: In Construction**
>
> The next development version is currently under construction on the `cpc-4.0` branch.
> Version **3.1** remains the latest stable release.

## Current Version

The latest stable version is **3.1**.

## Maintenance Policy

- The current stable release is **3.1**.
- The next development version is being built and tested on `cpc-4.0`.
- Bug fixes, compatibility updates, and documentation improvements are welcome.
- New stable releases will be published after development and testing are complete.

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

**License:** This project is licensed under the [MIT License](LICENSE).
