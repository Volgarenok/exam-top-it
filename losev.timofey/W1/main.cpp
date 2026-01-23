#include <iostream>

namespace losev {

}

int main (int argc, char **argv)
{
  if (argc != 2) {
    std::cerr << "Invalid command line arguments\n";
    return 4;
  }
  return 0;
}
