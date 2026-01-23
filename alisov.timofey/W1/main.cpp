#include <iostream>
#include <cstring>

static bool isTraitInAllowedList(const std::string &t)
{
  return t == "size" || t == "median" || t == "maxln" || t == "maxseq" || t == "minln" ||
         t == "minseq" || t == "negative" || t == "positive" || t == "medianln" || t == "empty" ||
         t == "sum-negative" || t == "sum-positive" || t == "average" || t == "sigma" ||
         t == "dobsov" || t == "all";
}
int main(int argc, char **argv)
{
  if (argc != 2)
  {
    std::cerr << "Invalid command line argument\n";
    return 4;
  }
  std::string trait = argv[1];
  if (!isTraitInAllowedList(trait))
  {
    std::cerr << "Trait is not in the list\n";
    return 5;
  }

  std::cout << "<NOT SUPPORT>\n";
  return 0;
}
