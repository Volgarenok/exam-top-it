#include <iostream>
#include <cstdlib>
#include <cstring>

namespace karpenko
{
  void printErrorAndExit(const char* message, int exitCode)
  {
    std::cerr << message << std::endl;
    std::exit(exitCode);
  }
  
  bool stringsEqual(const char* a, const char* b)
  {
    while (*a && *b && *a == *b)
    {
      ++a;
      ++b;
    }
    return *a == *b;
  }
  
  bool isSupportedTrait(const char* trait) {
    const char* supportedTraits[] = {"size", "negative", "positive"};
    for (const char* supportedTrait : supportedTraits)
    {
      if (stringsEqual(trait, supportedTrait))
      {
        return true;
      }
    }
    return false;
  }
}

int main(int argc, char* argv[])
{
  if (argc != 2)
  {
    karpenko::printErrorAndExit("Incorrect command line arguments", 4);
  }

  const char* trait = argv[1];
  
  if (!karpenko::isSupportedTrait(trait))
  {
    std::cout << "<NOT SUPPORT>" << std::endl;
    return 0;
  }

  long long totalSize = 0;
  long long count = 0;
  
  while (std::cin)
  {
    if (!(std::cin >> count))
    {
      if (std::cin.eof())
      {
        break;
      }
      karpenko::printErrorAndExit("Failed to parse number", 2);
    }
    
    if (count < 0)
    {
      karpenko::printErrorAndExit("Failed to parse number", 2);
    }

    for (long long i = 0; i < count; ++i)
    {
      long long temp;
      if (!(std::cin >> temp))
      {
        karpenko::printErrorAndExit("Failed to parse number", 2);
      }
    }
    
    totalSize += count;
  }

  if (std::cin.eof() && totalSize == 0)
  {
    karpenko::printErrorAndExit("No elements found", 3);
  }

  if (karpenko::stringsEqual(trait, "size"))
  {
    std::cout << totalSize << std::endl;
  } else
    {
    std::cout << "0" << std::endl;
  }

  return 0;
}
