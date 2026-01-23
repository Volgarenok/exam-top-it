#include <iostream>

int main(int argc, char* argv[])
{
  if (argc != 2)
  {
    std::cerr << "Incorrect number of arguments\n";
    return 4;
  }

  size_t size = 0;
  std::cin >> size;

  if (std::cin.eof())
  {
    std::cerr << "Empty input\n";
    return 6;
  }

  if (std::cin.fail())
  {
    std::cerr << "Failed to read number\n";
    return 2;
  }

  if (size == 0)
  {
    std::cerr << "No elements\n";
    return 3;
  }

  int value = 0;
  for (size_t i = 0; i < size; ++i)
  {
    std::cin >> value;
    if (std::cin.fail())
    {
      std::cerr << "Failed to read number\n";
      return 2;
    }
  }
  
  std::cout << size << "\n";
  return 0;
}