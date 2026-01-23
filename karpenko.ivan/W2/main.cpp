#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cstring>
#include <climits>

namespace karpenko
{
  const int MAX_TRAIT_LENGTH = 20;

  struct Sequence
  {
    long long* elements;
    long long size;
  };

  struct FileData
  {
    std::ifstream* files;
    int count;
  };

  void printErrorAndExit(const char* message, int exitCode)
  {
    std::cerr << message << std::endl;
    std::exit(exitCode);
  }

  bool stringsEqual(const char* first, const char* second)
  {
    int index = 0;
    while (first[index] != '\0' && second[index] != '\0' && first[index] == second[index])
    {
      ++index;
    }
    return first[index] == second[index];
  }

  bool isSupportedTrait(const char* trait)
  {
    const char* supportedTraits[] = {"size", "negative", "positive"};
    for (int i = 0; i < 3; ++i)
    {
      if (stringsEqual(trait, supportedTraits[i]))
      {
        return true;
      }
    }
    return false;
  }

  void validateCommandLineArguments(int argc, char* argv[])
  {
    if (argc < 4)
    {
      printErrorAndExit("Usage: ./lab trait output input1 input2 ...", 1);
    }

    const char* trait = argv[1];
    int traitLength = 0;
    while (trait[traitLength] != '\0' && traitLength < MAX_TRAIT_LENGTH)
    {
      ++traitLength;
    }

    if (traitLength >= MAX_TRAIT_LENGTH)
    {
      std::cerr << "Trait name too long" << std::endl;
      std::exit(5);
    }

    if (!isSupportedTrait(trait))
    {
      std::cerr << "Trait not supported" << std::endl;
      std::exit(5);
    }
  }
}

int main(int argc, char* argv[])
{
  karpenko::validateCommandLineArguments(argc, argv);
  
  std::cout << "Program started with trait: " << argv[1] << std::endl;
  std::cout << "Output file: " << argv[2] << std::endl;
  std::cout << "Input files count: " << (argc - 3) << std::endl;

  return 0;
}
