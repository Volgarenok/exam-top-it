#include <iostream>
#include <cstddef>

int main(int argc, char** argv)
{
  if(argc != 1)
  {
    std::cerr << "Only one argument\n";
    return 4;
  }

  char** trait = nullptr;
  try
  {
    trait = argv;
  }
  catch(const std::exception& e)
  {
    std::cerr << e.what() << '\n';
  }
  
  return 0;
}
