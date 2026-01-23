#include <iostream>
#include <cstring>

namespace shigarev {

int main(int argc, char** argv)
{
  if (argc != 2) {
    return 4;
  }

  const char* const trait = argv[1];

  const bool supported =
    std::strcmp(trait, "size") == 0;

  if (!supported) {
    std::cout << "<NOT SUPPORT>\n";
    return 0;
  }

  return 0;
}

}

