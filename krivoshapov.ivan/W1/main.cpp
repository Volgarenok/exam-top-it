#include <iostream>
#include <cstdlib>
#include <cstring>

namespace krivoshapov
{
  struct Sequence
  {
    int *data;
    size_t size;
  };

  void printError(const char *message, int code)
  {
    std::cerr << message << std::endl;
    std::exit(code);
  }

  bool isValidTrait(const char *trait)
  {
    const char *supportedTraits[] = {"size", "negative", "positive"};
    const size_t traitsCount = 3;

    for (size_t i = 0; i < traitsCount; ++i)
    {
      if (std::strcmp(trait, supportedTraits[i]) == 0)
      {
        return true;
      }
    }
    return false;
  }
}

int main(int argc, char *argv[])
{
  if (argc != 2)
  {
    krivoshapov::printError("Invalid number of arguments", 4);
  }

  const char *trait = argv[1];
  if (!krivoshapov::isValidTrait(trait))
  {
    std::cout << "NOT SUPPORT" << std::endl;
    return 0;
  }

  std::cout << "Trait: " << trait << std::endl;
  return 0;
}
