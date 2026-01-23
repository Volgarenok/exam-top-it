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

int main(int argc, char* argv[])
{
  namespace luk = lukashevich;
  if (argc != 2)
  {
    std::cerr << "invalig number arguments\n";
    return 4;
  }

  std::string trait = argv[1];

  const char* allTraits[] = {
    "size", "median", "maxln", "maxseq", "minln", "minseq",
    "negative", "positive", "medianln", "empty", "sum-negative",
    "sum-positive", "average", "sigma", "dobsov", "all"
  };
  const int allTraitsCount = 16;

  bool found = false;
  for (int i = 0; i < allTraitsCount; ++i)
  {
    if (trait == allTraits[i])
    {
      found = true;
      break;
    }
  }

  if (!found)
  {
    std::cerr << "Wrong trait\n";
    return 5;
  }

  const char* goodTraits[] = {"size", "maxln", "minln"};
  const int goodTraitscount = 3;

  bool isGood = false;
  for (int i = 0; i < goodTraitscount; ++i)
  {
    if (trait == goodTraits[i])
    {
      isGood = true;
      break;
    }
  }

  if (!isGood)
  {
    std::cout << "< NOT SUPPORT >\n";
    return 0;
  }

  int** sequences = nullptr;
  int* sequenceSizes = nullptr;
  int sequencesCount = 0;
  int sequenceValue = 8;

  try
  {
    sequences = new int*[sequenceValue];
    sequenceSizes = new int[sequenceValue];
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "failed memory\n";
    return 1;
  }

  int totalElements = 0;
  bool hasElements = false;
  bool hasSequency = false;

  try
  {
    while (true)
    {
      int size;
      if (!luk::readInt(size, true))
      {
        break;
      }

      if (size < 0)
      {
        std::cerr << "size cant be negativ\n";
        for (int i = 0; i < sequencesCount; ++i)
        {
          delete[] sequences[i];
        }
        delete[] sequences;
        delete[] sequenceSizes;
        return 2;
      }

       hasSequency = true;

      if (sequencesCount >= sequenceValue)
      {
        int newCapacity = sequenceValue * 2;
        int** newSequences = nullptr;
        int* newSizes = nullptr;

        try
        {
          newSequences = new int*[newCapacity];
          newSizes = new int[newCapacity];
        }
        catch (const std::bad_alloc&)
        {
          std::cerr << "Memory allocation failed\n";
          for (int i = 0; i < sequencesCount; ++i)
          {
            delete[] sequences[i];
          }
          delete[] sequences;
          delete[] sequenceSizes;
          return 1;
        }

        for (int i = 0; i < sequencesCount; ++i)
        {
          newSequences[i] = sequences[i];
          newSizes[i] = sequenceSizes[i];
        }

        delete[] sequences;
        delete[] sequenceSizes;

        sequences = newSequences;
        sequenceSizes = newSizes;
        sequenceValue = newCapacity;
      }

      int* sequence = nullptr;
      try
      {
        sequence = new int[size];
      }
      catch (const std::bad_alloc&)
      {
        std::cerr << "failed memory\n";
        for (int i = 0; i < sequencesCount; ++i)
        {
          delete[] sequences[i];
        }
        delete[] sequences;
        delete[] sequenceSizes;
        return 1;
      }

      for (int i = 0; i < size; ++i)
      {
        int element;
        luk::readInt(element);
        sequence[i] = element;
        totalElements++;
        hasElements = true;
      }

      sequences[sequencesCount] = sequence;
      sequenceSizes[sequencesCount] = size;
      sequencesCount++;
    }
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "failed memory\n";
    for (int i = 0; i < sequencesCount; ++i)
    {
      delete[] sequences[i];
    }
    delete[] sequences;
    delete[] sequenceSizes;
    return 1;
  }

  if (!hasSequency)
  {
    std::cerr << "empty input\n";
    return 6;
  }

  if (!hasElements)
  {
    std::cerr << "no elements\n";
    for (int i = 0; i < sequencesCount; ++i)
    {
      delete[] sequences[i];
    }
    delete[] sequences;
    delete[] sequenceSizes;
    return 3;
  }

  if (trait == "size")
  {
    std::cout << totalElements << "\n";
  }
  else if (trait == "maxln")
  {
    int maxLen = 0;
    for (int i = 0; i < sequencesCount; ++i)
    {
      if (sequenceSizes[i] > maxLen)
      {
        maxLen = sequenceSizes[i];
      }
    }
    std::cout << maxLen << "\n";
  }
  else if (trait == "minln")
  {
    if (sequencesCount == 0)
    {
      std::cout << 0 << "\n";
    }
    else
    {
      int minLen = sequenceSizes[0];
      for (int i = 1; i < sequencesCount; ++i)
      {
        if (sequenceSizes[i] < minLen)
        {
          minLen = sequenceSizes[i];
        }
      }
      std::cout << minLen << "\n";
    }
  }

  for (int i = 0; i < sequencesCount; ++i)
  {
    delete[] sequences[i];
  }
  delete[] sequences;
  delete[] sequenceSizes;

  return 0;
}

