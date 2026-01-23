#include <iostream>
#include <cstddef>

int main(int argc, char** argv)
{
  if(argc != 1)
  {
    std::cerr << "Only one argument\n";
    return 4;
  }

  return 0;
}
