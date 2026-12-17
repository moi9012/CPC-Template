#include <cstdio>
#include <string>
#include <unistd.h>

int main(int argc, char **argv) {
  if (argc < 2) return 2;
  const std::string base = argv[1];
  freopen((base + ".in").c_str(), "r", stdin);
  freopen((base + ".out").c_str(), "w", stdout);

  std::string executable = argv[0];
  const std::size_t slash = executable.find_last_of('/');
  executable = slash == std::string::npos ? "" : executable.substr(0, slash + 1);
  executable += "cpcl_gaussian_elimination_other_std_oj";
  execl(executable.c_str(), executable.c_str(), static_cast<char *>(nullptr));
  return 127;
}
