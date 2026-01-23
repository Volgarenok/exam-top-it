#include <iostream>
#include <cstddef>

namespace vasyakin
{
  bool strEqual(const char * str1, const char * str2)
  {
    if (str1 == nullptr || str2 == nullptr)
    {
      return false;
    }
    size_t i = 0;
    while (str1[i] != '\0' && str2[i] != '\0')
    {
      if (str1[i] != str2[i])
      {
        return false;
      }
      ++i;
    }
    return (str1[i] == '\0' && str2[i] == '\0');
  }

  int calcSize(const int ** a, const int * b, int c)
  {
    int size = 0;
    for (size_t i = 0 ; i < c; ++i)
    {
      size += b[i];
    }
    return size;
  }

  int calcNeg(int ** a, int * b, int c)
  {
    int count = 0;
    for (size_t i = 0; i < c; ++i)
    {
      for (size_t j = 0; j < b[i]; ++j)
      {
        if (a[i][j] < 0)
        {
          ++count;
        }
      }
    }
    return count;
  }
  int calcPos(int ** a, int * b, int c)
  {
    int count = 0;
    for (size_t i = 0; i < c; ++i)
    {
      for (size_t j = 0; j < b[i]; ++j)
      {
        if (a[i][j] > 0)
        {
          ++count;
        }
      }
    }
    return count;
  }
}

int main(int argc, char ** argv)
{
  if (argc != 2)
  {
    std::cerr << "Invalid arguments\n";
    return 4;
  }
  const char * trait = argv[1];
  const bool is_size = vasyakin::strEqual(trait, "size");
  const bool is_negative = vasyakin::strEqual(trait, "negative");
  const bool is_positive = vasyakin::strEqual(trait, "positive");
  if (!is_size && !is_negative && !is_positive)
  {
    std::cerr << "<NOT SUPPORT>\n";
    return 5;
  }
  if (std::cin.eof())
  {
    std::cerr << "Input is empty\n";
    return 6;
  }
  int ** sequences = nullptr;
  int * seqSizes = nullptr;
  int seqCount = 0;
  int capacity = 0;

  bool hasError = false;
  bool hasElements = false;
  int returnCode = 0;

  int count = 0;
  while (std::cin >> count)
  {
    if (count < 0) 
    {
      std::cerr << "Invalid sequence size\n";
      hasError = true;
      returnCode = 2;
      break;
    }
    if (seqCount >= capacity) 
    {
      int newCapacity = (capacity == 0) ? 4 : capacity * 2;
      int ** newSequences = new int * [newCapacity];
      for (int i = 0; i < seqCount; ++i)
      {
        newSequences[i] = sequences[i];
      }
      if (sequences)
      {
        delete[] sequences;
      }
      sequences = newSequences;
      
      int * newSeqSizes = new int[newCapacity];
      for (int i = 0; i < seqCount; ++i)
      {
        newSeqSizes[i] = seqSizes[i];
      }
      if (seqSizes)
      {
        delete[] seqSizes;
      }
      seqSizes = newSeqSizes;
      capacity = newCapacity;
    }
    try
    {
      sequences[seqCount] = new int[count];
    }
    catch (const std::bad_alloc&)
    {
      std::cerr << "Memory allocation failed\n";
      hasError = true;
      returnCode = 1;
      break;
    }
    seqSizes[seqCount] = count;
    if (count > 0)
    {
      hasElements = true;
    }
    bool seqError = false;
    for (int i = 0; i < count; ++i)
    {
      if (!(std::cin >> sequences[seqCount][i]))
      {
        std::cerr << "Failed to read element\n";
        hasError = true;
        seqError = true;
        returnCode = 2;
        break;
      }
    }
    if (seqError)
    {
      delete[] sequences[seqCount];
      break;
    }
    seqCount++;
  }
  
  if (!hasError && std::cin.eof() && count > 0) 
  {
    std::cerr << "Incomplete sequence at EOF\n";
    hasError = true;
    returnCode = 7;
  }

  else if (!hasError && !std::cin.eof() && std::cin.fail()) 
  {
    std::cerr << "Input error\n";
    hasError = true;
    returnCode = 2;
  }

  if (!hasError && !hasElements)
  {
    std::cerr << "No elements in input\n";
    returnCode = 3;
    hasError = true;
  }
  int result = 0;
  if (!hasError)
  {
    if (vasyakin::strEqual(trait, "size"))
    {
      result = vasyakin::calcSize(sequences, seqSizes, seqCount);
    } 
    else if (vasyakin::strEqual(trait, "negative"))
    {
      result = vasyakin::calcNeg(sequences, seqSizes, seqCount);
    } 
    else if (vasyakin::strEqual(trait, "positive"))
    {
      result = vasyakin::calcPos(sequences, seqSizes, seqCount);
    }
    std::cout << result << "\n";
  }
  if (sequences)
  {
    for (int i = 0; i < seqCount; ++i) 
    {
      delete[] sequences[i];
    }
    delete[] sequences;
  }
  delete[] seqSizes;
  return returnCode;
}
