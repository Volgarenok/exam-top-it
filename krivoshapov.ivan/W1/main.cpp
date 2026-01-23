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

  Sequence *readSequences(size_t *count, bool *hasEmpty, bool *hasError)
  {
    *count = 0;
    *hasEmpty = false;
    *hasError = false;

    const size_t initialCapacity = 10;
    size_t capacity = initialCapacity;

    Sequence *sequences = static_cast<Sequence *>(std::malloc(capacity * sizeof(Sequence)));
    if (sequences == nullptr)
    {
      printError("Memory allocation failed", 1);
    }

    while (true)
    {
      int currentSize;
      if (!(std::cin >> currentSize))
      {
        if (std::cin.eof())
        {
          break;
        }
        *hasError = true;
        return sequences;
      }

      if (currentSize == 0)
      {
        *hasEmpty = true;
        continue;
      }

      if (currentSize < 0)
      {
        *hasError = true;
        return sequences;
      }

      int *data = static_cast<int *>(std::malloc(currentSize * sizeof(int)));
      if (data == nullptr)
      {
        for (size_t i = 0; i < *count; ++i)
        {
          std::free(sequences[i].data);
        }
        std::free(sequences);
        printError("Memory allocation failed", 1);
      }

      for (int i = 0; i < currentSize; ++i)
      {
        if (!(std::cin >> data[i]))
        {
          std::free(data);
          for (size_t j = 0; j < *count; ++j)
          {
            std::free(sequences[j].data);
          }
          std::free(sequences);
          *hasError = true;
          return nullptr;
        }
      }

      if (*count >= capacity)
      {
        const size_t newCapacity = capacity * 2;
        Sequence *newSequences = static_cast<Sequence *>(
            std::realloc(sequences, newCapacity * sizeof(Sequence)));

        if (newSequences == nullptr)
        {
          std::free(data);
          for (size_t i = 0; i < *count; ++i)
          {
            std::free(sequences[i].data);
          }
          std::free(sequences);
          printError("Memory allocation failed", 1);
        }

        sequences = newSequences;
        capacity = newCapacity;
      }

      sequences[*count].data = data;
      sequences[*count].size = static_cast<size_t>(currentSize);
      (*count)++;
    }

    return sequences;
  }

  size_t calculateTotalSize(const Sequence *sequences, size_t count)
  {
    if (sequences == nullptr)
    {
      return 0;
    }

    size_t total = 0;
    for (size_t i = 0; i < count; ++i)
    {
      total += sequences[i].size;
    }
    return total;
  }

  size_t countNegative(const Sequence *sequences, size_t count)
  {
    if (sequences == nullptr)
    {
      return 0;
    }

    size_t total = 0;
    for (size_t i = 0; i < count; ++i)
    {
      const Sequence &seq = sequences[i];
      for (size_t j = 0; j < seq.size; ++j)
      {
        if (seq.data[j] < 0)
        {
          total++;
        }
      }
    }
    return total;
  }

  size_t countPositive(const Sequence *sequences, size_t count)
  {
    if (sequences == nullptr)
    {
      return 0;
    }

    size_t total = 0;
    for (size_t i = 0; i < count; ++i)
    {
      const Sequence &seq = sequences[i];
      for (size_t j = 0; j < seq.size; ++j)
      {
        if (seq.data[j] > 0)
        {
          total++;
        }
      }
    }
    return total;
  }

  void freeSequences(Sequence *sequences, size_t count)
  {
    if (sequences == nullptr)
    {
      return;
    }

    for (size_t i = 0; i < count; ++i)
    {
      std::free(sequences[i].data);
    }
    std::free(sequences);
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

  size_t seqCount = 0;
  bool hasEmpty = false;
  bool hasError = false;

  krivoshapov::Sequence *sequences = krivoshapov::readSequences(&seqCount, &hasEmpty, &hasError);

  if (hasError)
  {
    krivoshapov::freeSequences(sequences, seqCount);
    krivoshapov::printError("Error reading input", 2);
  }

  if (seqCount == 0 && !hasEmpty)
  {
    krivoshapov::freeSequences(sequences, seqCount);
    krivoshapov::printError("No input data", 6);
  }

  if (seqCount == 0 && hasEmpty)
  {
    krivoshapov::freeSequences(sequences, seqCount);
    krivoshapov::printError("No elements in sequences", 3);
  }

  if (std::strcmp(trait, "size") == 0)
  {
    const size_t totalSize = krivoshapov::calculateTotalSize(sequences, seqCount);
    std::cout << totalSize << std::endl;
  }
  else if (std::strcmp(trait, "negative") == 0)
  {
    const size_t negativeCount = krivoshapov::countNegative(sequences, seqCount);
    std::cout << negativeCount << std::endl;
  }
  else if (std::strcmp(trait, "positive") == 0)
  {
    const size_t positiveCount = krivoshapov::countPositive(sequences, seqCount);
    std::cout << positiveCount << std::endl;
  }
  else
  {
    std::cout << "NOT SUPPORT" << std::endl;
  }

  krivoshapov::freeSequences(sequences, seqCount);
  return 0;
}
