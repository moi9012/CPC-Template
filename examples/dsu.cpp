#include <iostream>
#include <CPL/DS/DSU.hpp>

int main() {
  CPL::DSU dsu(5);
  dsu.unite(0, 1);
  dsu.unite(1, 2);

  std::cout << std::boolalpha << dsu.connected(0, 2) << '\\n';
  std::cout << dsu.size(0) << '\\n';
}
