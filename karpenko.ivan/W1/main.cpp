#include <iostream>
#include <cstdlib>
#include <cstring>

namespace karpenko
{
    struct Sequence
  {
    long long* elements;
    long long size;
  };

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
  
  bool isSupportedTrait(const char* trait)
  {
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

  const long long INITIAL_CAPACITY = 100;
  long long* allElements = new long long[INITIAL_CAPACITY];
  long long capacity = INITIAL_CAPACITY;
  long long totalSize = 0;

  while (std::cin)
  {
    long long count = 0;
    if (!(std::cin >> count))
    {
      if (std::cin.eof())
      {
        break;
      }
      delete[] allElements;
      karpenko::printErrorAndExit("Failed to parse number", 2);
    }
    
    if (count < 0)
    {
      delete[] allElements;
      karpenko::printErrorAndExit("Failed to parse number", 2);
    }

    if (totalSize + count > capacity)
    {
      long long newCapacity = capacity * 2;
      while (totalSize + count > newCapacity)
      {
        newCapacity *= 2;
      }
      
      long long* newArray = new long long[newCapacity];
      for (long long i = 0; i < totalSize; ++i)
      {
        newArray[i] = allElements[i];
      }
      delete[] allElements;
      allElements = newArray;
      capacity = newCapacity;
    }

    for (long long i = 0; i < count; ++i)
    {
      if (!(std::cin >> allElements[totalSize + i]))
      {
        delete[] allElements;
        karpenko::printErrorAndExit("Failed to parse number", 2);
      }
    }
    
    totalSize += count;
  }

  if (std::cin.eof() && totalSize == 0)
  {
    delete[] allElements;
    karpenko::printErrorAndExit("No elements found", 3);
  }

  if (karpenko::stringsEqual(trait, "size"))
  {
    std::cout << totalSize << std::endl;
  }
  else if (karpenko::stringsEqual(trait, "negative"))
  {
    long long negativeCount = 0;
    for (long long i = 0; i < totalSize; ++i)
    {
      if (allElements[i] < 0)
      {
        ++negativeCount;
      }
    }
    std::cout << negativeCount << std::endl;
  }
  else if (karpenko::stringsEqual(trait, "positive"))
  {
    long long positiveCount = 0;
    for (long long i = 0; i < totalSize; ++i)
    {
      if (allElements[i] > 0)
      {
        ++positiveCount;
      }
    }
    std::cout << positiveCount << std::endl;
  }

  delete[] allElements;
  return 0;
}
