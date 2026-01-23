#include <iostream>
#include <cstring>

struct Sequence
{
  int *data;
  std::size_t length;
};

bool readSequence(Sequence &sequence)
{
  std::size_t length = 0;

  if (!(std::cin >> length))
  {
    return false;
  }

  sequence.length = length;
  sequence.data = nullptr;

  if (length == 0)
  {
    return true;
  }

  try
  {
    sequence.data = new int[length];
  }
  catch (...)
  {
    std::exit(1);
  }

  for (std::size_t index = 0; index < length; ++index)
  {
    if (!(std::cin >> sequence.data[index]))
    {
      std::exit(6);
    }
  }

  return true;
}

void updateCounters(const Sequence &sequence,
                    std::size_t &totalSize,
                    std::size_t &positiveCount,
                    std::size_t &negativeCount,
                    std::size_t &emptyCount)
{
  totalSize += sequence.length;

  if (sequence.length == 0)
  {
    ++emptyCount;
    return;
  }

  for (std::size_t index = 0; index < sequence.length; ++index)
  {
    if (sequence.data[index] > 0)
    {
      ++positiveCount;
    }
    else if (sequence.data[index] < 0)
    {
      ++negativeCount;
    }
  }
}

int main(int argc, char *argv[])
{
  if (argc != 2)
  {
    std::cerr << "Invalid command line arguments\n";
    return 4;
  }

  const char *trait = argv[1];

  const bool isSize = std::strcmp(trait, "size") == 0;
  const bool isPositive = std::strcmp(trait, "positive") == 0;
  const bool isNegative = std::strcmp(trait, "negative") == 0;
  const bool isEmpty = std::strcmp(trait, "empty") == 0;

  if (!isSize && !isPositive && !isNegative && !isEmpty)
  {
    std::cout << "<NOT SUPPORT>\n";
    return 0;
  }

  Sequence *sequences = nullptr;
  std::size_t sequenceCount = 0;

  std::size_t totalSize = 0;
  std::size_t positiveCount = 0;
  std::size_t negativeCount = 0;
  std::size_t emptyCount = 0;

  while (true)
  {
    Sequence sequence;

    if (!readSequence(sequence))
    {
      break;
    }

    Sequence *newSequences = nullptr;

    try
    {
      newSequences = new Sequence[sequenceCount + 1];
    }
    catch (...)
    {
      return 1;
    }

    for (std::size_t index = 0; index < sequenceCount; ++index)
    {
      newSequences[index] = sequences[index];
    }

    newSequences[sequenceCount] = sequence;

    delete[] sequences;
    sequences = newSequences;

    updateCounters(sequence,
                   totalSize,
                   positiveCount,
                   negativeCount,
                   emptyCount);

    ++sequenceCount;
  }

  if (sequenceCount == 0)
  {
    return 6;
  }

  if (isSize)
  {
    std::cout << totalSize << '\n';
  }

  if (isPositive)
  {
    std::cout << positiveCount << '\n';
  }

  if (isNegative)
  {
    std::cout << negativeCount << '\n';
  }

  if (isEmpty)
  {
    std::cout << emptyCount << '\n';
  }

  for (std::size_t index = 0; index < sequenceCount; ++index)
  {
    delete[] sequences[index].data;
  }

  delete[] sequences;
}

