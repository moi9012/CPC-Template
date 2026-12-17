#include <cstdio>
#include <string>

#define main gaussian_elimination_std_main
#include "gaussian_elimination.cpp"
#undef main

int main(int argc, char **argv) {
  if (argc > 1) {
    std::string base = argv[1];
    freopen((base + ".in").c_str(), "r", stdin);
    freopen((base + ".out").c_str(), "w", stdout);
  }
  return gaussian_elimination_std_main();
}
