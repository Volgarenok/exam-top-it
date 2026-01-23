#include <string>

namespace bukreev
{
  int getTrait(std::string traitName);
}

int main(int argc, char* argv[])
{
  if (argc < 2 || argc > 2)
  {
    return 4;
  }

  std::string traitName = argv[1];

  int trait = bukreev::getTrait(traitName);
  if (trait == 0)
  {
    return 5;
  }
}

int bukreev::getTrait(std::string traitName)
{
  if (traitName == "size")
  {
    return 1;
  }
  if (traitName == "median")
  {
    return 2;
  }
  if (traitName == "maxln")
  {
    return 3;
  }
  if (traitName == "maxseq")
  {
    return 4;
  }
  if (traitName == "minln")
  {
    return 5;
  }
  if (traitName == "minseq")
  {
    return 6;
  }
  if (traitName == "negative")
  {
    return 7;
  }
  if (traitName == "positive")
  {
    return 8;
  }
  if (traitName == "medianln")
  {
    return 9;
  }
  if (traitName == "empty")
  {
    return 10;
  }
  if (traitName == "sum-negative")
  {
    return 11;
  }
  if (traitName == "sum-positive")
  {
    return 12;
  }
  if (traitName == "average")
  {
    return 13;
  }
  if (traitName == "sigma")
  {
    return 14;
  }
  if (traitName == "dobsov")
  {
    return 15;
  }
  if (traitName == "all")
  {
    return 16;
  }
  return 0;
}
