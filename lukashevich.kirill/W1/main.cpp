#include <iostream>
#include <cstddef>
#include <cctype>
#include <iomanip>

namespace lukashevich
{
  bool readInt(int& value, bool allowEOF = false)
  {
    std::cin >> value;
    if (std::cin.eof())
    {
      if (allowEOF) return false;
      std::cerr << "wrong EOF\n";
      std::exit(7);
    }
    if (std::cin.fail())
    {
      std::cerr << "wrong input\n";
      std::exit(2);
    }
    return true;
  }
}

int main()
{
  return 0;
}
