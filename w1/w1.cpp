#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

int main(int argc, char* argv[])
{
  if (argc != 2)
  {
    std::cerr << "Usage: " << argv[0] << " trait" << std::endl;
    return 4;
  }

  std::string trait = argv[1];

  std::vector<std::string> allTraits = {
    "size", "median", "maxln", "maxseq", "minln", "minseq",
    "negative", "positive", "medianln", "empty", "sum-negative",
    "sum-positive", "average", "sigma", "dobsov", "all"
  };

  if (std::find(allTraits.begin(), allTraits.end(), trait) == allTraits.end())
  {
    std::cerr << "Invalid trait" << std::endl;
    return 5;
  }

  if (trait != "size" && trait != "positive" && trait != "negative")
  {
    std::cout << "<NOT SUPPORT>" << std::endl;
    return 0;
  }

  std::vector<std::vector<int>> sequences;
  std::vector<int> allElements;

  int sequenceSize;
  while (std::cin >> sequenceSize)
  {
    if (sequenceSize < 0)
    {
      std::cerr << "Invalid sequence size" << std::endl;
      return 2;
    }

    if (sequenceSize == 0)
    {
      sequences.push_back(std::vector<int>());
      continue;
    }

    std::vector<int> currentSequence;
    currentSequence.reserve(sequenceSize);

    for (int i = 0; i < sequenceSize; ++i)
    {
      int element;
      if (!(std::cin >> element))
      {
        std::cerr << "Failed to read element" << std::endl;
        return 7;
      }
      currentSequence.push_back(element);
      allElements.push_back(element);
    }

    sequences.push_back(currentSequence);
  }

  if (sequences.empty() && std::cin.eof())
  {
    std::cerr << "Empty input" << std::endl;
    return 6;
  }

  if (allElements.empty())
  {
    std::cerr << "No elements in sequences" << std::endl;
    return 3;
  }

  if (trait == "size")
  {
    std::cout << allElements.size() << std::endl;
  }
  else if (trait == "positive" || trait == "negative")
  {
    int positiveCount = 0;
    int negativeCount = 0;

    for (int element : allElements)
    {
      if (element > 0)
      {
        ++positiveCount;
      }
      else if (element < 0)
      {
        ++negativeCount;
      }
    }

    if (trait == "positive")
    {
      std::cout << positiveCount << std::endl;
    }
    else
    {
      std::cout << negativeCount << std::endl;
    }
  }

  return 0;
}
