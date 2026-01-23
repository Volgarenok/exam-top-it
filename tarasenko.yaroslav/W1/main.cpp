#include <iostream>

bool is_supported(const char * trait)
{
  const char * traits[] = {
    "size", "median", "maxln", "maxseq", "minln", "minseq",
    "negative", "positive", "medianln", "empty",
    "sum-negative", "sum-positive", "average", "sigma",
    "dobsov", "all"
  };
  for (size_t i = 0; i < 16; ++i)
  {
    if (!(std::strcmp(traits[i], trait)))
    {
      return true;
    }
  }
  return false;
}

int main(int argc, char ** argv)
{
  if (argc != 2)
  {
    std::cerr << "incorrect arguments\n";
    return 4;
  }
  size_t count = 0;
  while (std::cin >> count)
  {
    if (!(std::cin >> count))
    {
      std::cerr << "empty input\n";
      return 6;
    }
    int * nums = new int[count];
    for (size_t i = 0; i < count; ++i)
    {
      if(!(std::cin >> nums[i]))
      {
        std::cerr << "incorrect input\n";
        return 2;
      }
    }
  }
}