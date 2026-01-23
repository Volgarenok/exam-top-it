#include <iostream>
#include <cstdlib>
#include <cstring>
#include <climits>

namespace karpenko
{
  struct Sequence
  {
    long long* elements;
    long long size;
  };

  const int MAX_TRAIT_LENGTH = 20;

  void printErrorAndExit(const char* message, int exitCode)
  {
    std::cerr << message << std::endl;
    std::exit(exitCode);
  }

  bool stringsEqual(const char* a, const char* b)
  {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0' && a[i] == b[i])
    {
      ++i;
    }
    return a[i] == b[i];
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

  void cleanupOnError(Sequence* sequences, long long sequenceCount)
  {
    if (sequences != nullptr)
    {
      for (long long i = 0; i < sequenceCount; ++i)
      {
        if (sequences[i].elements != nullptr)
        {
          delete[] sequences[i].elements;
        }
      }
      delete[] sequences;
    }
  }

  Sequence* readAllSequences(long long& sequenceCount, long long& totalElements)
  {
    const long long INITIAL_CAPACITY = 4;
    Sequence* sequences = nullptr;

    try
    {
      sequences = new Sequence[INITIAL_CAPACITY];
    }
    catch (const std::bad_alloc&)
    {
      printErrorAndExit("Memory allocation failed", 1);
    }

    long long capacity = INITIAL_CAPACITY;
    sequenceCount = 0;
    totalElements = 0;
    bool hasAnyElements = false;

    while (std::cin)
    {
      long long count = 0;
      if (!(std::cin >> count))
      {
        if (std::cin.eof() && sequenceCount == 0)
        {
          cleanupOnError(sequences, sequenceCount);
          printErrorAndExit("Input is empty", 6);
        }
        else if (std::cin.eof())
        {
          break;
        }
        else
        {
          cleanupOnError(sequences, sequenceCount);
          printErrorAndExit("Failed to parse number", 2);
        }
      }

      if (count < 0)
      {
        cleanupOnError(sequences, sequenceCount);
        printErrorAndExit("Failed to parse number", 2);
      }

      if (sequenceCount >= capacity)
      {
        long long newCapacity = capacity * 2;
        Sequence* newSequences = nullptr;

        try
        {
          newSequences = new Sequence[newCapacity];
        }
        catch (const std::bad_alloc&)
        {
          cleanupOnError(sequences, sequenceCount);
          printErrorAndExit("Memory allocation failed", 1);
        }

        for (long long i = 0; i < sequenceCount; ++i)
        {
          newSequences[i] = sequences[i];
        }
        delete[] sequences;
        sequences = newSequences;
        capacity = newCapacity;
      }

      sequences[sequenceCount].elements = nullptr;
      sequences[sequenceCount].size = count;

      if (count > 0)
      {
        hasAnyElements = true;
        try
        {
          sequences[sequenceCount].elements = new long long[count];
        }
        catch (const std::bad_alloc&)
        {
          cleanupOnError(sequences, sequenceCount);
          printErrorAndExit("Memory allocation failed", 1);
        }

        for (long long i = 0; i < count; ++i)
        {
          if (!(std::cin >> sequences[sequenceCount].elements[i]))
          {
            if (std::cin.eof())
            {
              cleanupOnError(sequences, sequenceCount + 1);
              printErrorAndExit("Insufficient elements in sequence", 7);
            }
            else
            {
              cleanupOnError(sequences, sequenceCount + 1);
              printErrorAndExit("Failed to parse number", 2);
            }
          }
        }
      }
      totalElements += count;
      ++sequenceCount;
    }

    if (!hasAnyElements && sequenceCount > 0)
    {
      cleanupOnError(sequences, sequenceCount);
      printErrorAndExit("No elements found", 3);
    }

    return sequences;
  }

  void freeSequences(Sequence* sequences, long long sequenceCount)
  {
    if (sequences != nullptr)
    {
      for (long long i = 0; i < sequenceCount; ++i)
      {
        if (sequences[i].elements != nullptr)
        {
          delete[] sequences[i].elements;
        }
      }
      delete[] sequences;
    }
  }

  void calculateAndPrint(const char* trait, Sequence* sequences, long long sequenceCount, long long totalElements)
  {
    if (stringsEqual(trait, "size"))
    {
      std::cout << totalElements << std::endl;
    }
    else if (stringsEqual(trait, "negative"))
    {
      long long negativeCount = 0;
      for (long long i = 0; i < sequenceCount; ++i)
      {
        const Sequence& seq = sequences[i];
        for (long long j = 0; j < seq.size; ++j)
        {
          if (seq.elements[j] < 0)
          {
            if (negativeCount == LLONG_MAX)
            {
              std::cout << LLONG_MAX << std::endl;
              return;
            }
            ++negativeCount;
          }
        }
      }
      std::cout << negativeCount << std::endl;
    }
    else if (stringsEqual(trait, "positive"))
    {
      long long positiveCount = 0;
      for (long long i = 0; i < sequenceCount; ++i)
      {
        const Sequence& seq = sequences[i];
        for (long long j = 0; j < seq.size; ++j)
        {
          if (seq.elements[j] > 0)
          {
            if (positiveCount == LLONG_MAX)
            {
              std::cout << LLONG_MAX << std::endl;
              return;
            }
            ++positiveCount;
          }
        }
      }
      std::cout << positiveCount << std::endl;
    }
  }
}

int main(int argc, char* argv[])
{
  if (argc != 2)
  {
    karpenko::printErrorAndExit("Incorrect command line arguments", 4);
  }

  const char* trait = argv[1];
  int traitLength = 0;
  while (trait[traitLength] != '\0' && traitLength < karpenko::MAX_TRAIT_LENGTH)
  {
    ++traitLength;
  }

  if (traitLength >= karpenko::MAX_TRAIT_LENGTH || !karpenko::isSupportedTrait(trait))
  {
    std::cerr << "Trait not supported" << std::endl;
    return 5;
  }

  long long sequenceCount = 0;
  long long totalElements = 0;

  karpenko::Sequence* sequences = nullptr;
  try
  {
    sequences = karpenko::readAllSequences(sequenceCount, totalElements);
    karpenko::calculateAndPrint(trait, sequences, sequenceCount, totalElements);
  }
  catch (...)
  {
    karpenko::freeSequences(sequences, sequenceCount);
    throw;
  }

  karpenko::freeSequences(sequences, sequenceCount);

  return 0;
}
