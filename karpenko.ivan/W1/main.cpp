#include <iostream>
#include <cstdlib>

namespace karpenko
{
  void printErrorAndExit(const char* message, int exitCode)
  {
    std::cerr << message << std::endl;
    std::exit(exitCode);
  }
}

int main(int argc, char* argv[])
{
  if (argc != 2)
  {
    karpenko::printErrorAndExit("Incorrect command line arguments", 4);
  }

  const char* trait = argv[1];

  bool supported = false;
  const char* supportedTraits[] = {"size", "negative", "positive"};
  
  for (const char* supportedTrait : supportedTraits)
  {
    bool match = true;
    const char* a = trait;
    const char* b = supportedTrait;
    while (*a && *b && *a == *b)
    {
      ++a;
      ++b;
    }
    if (*a == *b)
    {
      supported = true;
      break;
    }
  }
  
  if (!supported)
  {
    std::cout << "<NOT SUPPORT>" << std::endl;
    return 0;
  }

  std::cout << "0" << std::endl;
  return 0;
}
