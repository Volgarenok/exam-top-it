#include <iostream>
#include <string>

namespace parsov {
int run(int argc, char *argv[]);
}

int main(int argc, char *argv[]) { return parsov::run(argc, argv); }

int parsov::run(int argc, char *argv[]) {
  if (argc != 2) {
    return 4;
  }

  const std::string trait = argv[1];

  if (trait != "size") {
    std::cout << "<NOT SUPPORT>" << std::endl;
    return 5;
  }

  return 0;
}
