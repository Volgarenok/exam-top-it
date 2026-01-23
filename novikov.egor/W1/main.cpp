#include <cstdlib>
#include <cstring>
#include <iostream>

int main(int argc, char *argv[])
{
  if (argc != 2) {
    std::cerr << "Invalid number of arguments" << std::endl;
    return 4;
  }

  char *trait = argv[1];

  if (strcmp(trait, "size") == 0) {
  } else {
    std::cout << "<NOT SUPPORT>" << std::endl;
    return 0;
  }

  int value;
  while (std::cin >> value) {
  }

  return 0;
}