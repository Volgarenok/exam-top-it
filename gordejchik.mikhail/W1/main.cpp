#include <iostream>
#include <cstring>

namespace gordejchik
{

struct Sequence
{
  int* data;
  int size;
};

struct SequenceList
{
  Sequence* sequences;
  int count;
  int capacity;
};

void freeSequenceList(SequenceList& list)
{
  if (!list.sequences) {
    return;
  }

  for (int i = 0; i < list.count; ++i) {
    delete[] list.sequences[i].data;
  }

  delete[] list.sequences;
  list.sequences = nullptr;
  list.count = 0;
  list.capacity = 0;
}

bool addSequence(SequenceList& list, int* data, int size)
{
  if (list.count >= list.capacity) {
    const int newCapacity = list.capacity * 2;
    Sequence* newSequences = new (std::nothrow) Sequence[newCapacity]();

    if (!newSequences) {
      return false;
    }

    for (int i = 0; i < list.count; ++i) {
      newSequences[i] = list.sequences[i];
    }

    delete[] list.sequences;
    list.sequences = newSequences;
    list.capacity = newCapacity;
  }

  list.sequences[list.count].data = data;
  list.sequences[list.count].size = size;
  ++list.count;
  return true;
}

int getTotalSize(const SequenceList& list)
{
  int total = 0;
  for (int i = 0; i < list.count; ++i) {
    total += list.sequences[i].size;
  }
  return total;
}

int getMaxLength(const SequenceList& list)
{
  int maxLen = 0;
  for (int i = 0; i < list.count; ++i) {
    if (list.sequences[i].size > maxLen) {
      maxLen = list.sequences[i].size;
    }
  }
  return maxLen;
}

int getMinLength(const SequenceList& list)
{
  if (list.count == 0) {
    return 0;
  }

  int minLen = list.sequences[0].size;
  for (int i = 1; i < list.count; ++i) {
    if (list.sequences[i].size < minLen) {
      minLen = list.sequences[i].size;
    }
  }
  return minLen;
}

void printMaxSequence(const SequenceList& list)
{
  if (list.count == 0) {
    return;
  }

  int maxIndex = 0;
  for (int i = 1; i < list.count; ++i) {
    if (list.sequences[i].size > list.sequences[maxIndex].size) {
      maxIndex = i;
    }
  }

  std::cout << list.sequences[maxIndex].size;
  for (int i = 0; i < list.sequences[maxIndex].size; ++i) {
    std::cout << " " << list.sequences[maxIndex].data[i];
  }
  std::cout << "\n";
}

void printMinSequence(const SequenceList& list)
{
  if (list.count == 0) {
    return;
  }

  int minIndex = 0;
  for (int i = 1; i < list.count; ++i) {
    if (list.sequences[i].size < list.sequences[minIndex].size) {
      minIndex = i;
    }
  }

  std::cout << list.sequences[minIndex].size;
  for (int i = 0; i < list.sequences[minIndex].size; ++i) {
    std::cout << " " << list.sequences[minIndex].data[i];
  }
  std::cout << "\n";
}

int countNegative(const SequenceList& list)
{
  int result = 0;

  for (int i = 0; i < list.count; ++i) {
    for (int j = 0; j < list.sequences[i].size; ++j) {
      if (list.sequences[i].data[j] < 0) {
        ++result;
      }
    }
  }

  return result;
}

void processCharacteristic(const char* trait, const SequenceList& list)
{
  if (std::strcmp(trait, "size") == 0) {
    std::cout << getTotalSize(list) << "\n";

  } else if (std::strcmp(trait, "maxln") == 0) {
    std::cout << getMaxLength(list) << "\n";

  } else if (std::strcmp(trait, "minln") == 0) {
    std::cout << getMinLength(list) << "\n";

  } else if (std::strcmp(trait, "maxseq") == 0) {
    printMaxSequence(list);

  } else if (std::strcmp(trait, "minseq") == 0) {
    printMinSequence(list);

  } else if (std::strcmp(trait, "negative") == 0) {
    std::cout << countNegative(list) << "\n";

  } else {
    std::cout << "<NOT SUPPORT>\n";
  }
}

} // namespace gordejchik

int main(int argc, char* argv[])
{
  if (argc != 2) {
    std::cerr << "Incorrect number of arguments\n";
    return 4;
  }

  gordejchik::SequenceList list{};
  list.capacity = 4;
  list.sequences = new (std::nothrow) gordejchik::Sequence[list.capacity]();

  if (!list.sequences) {
    std::cerr << "Memory allocation failed\n";
    return 1;
  }

  bool hasInput = false;
  bool hasElements = false;

  while (true) {
    int size = 0;

    if (!(std::cin >> size)) {
      if (std::cin.eof()) {
        break;
      }
    gordejchik::freeSequenceList(list);
      return 2;
    }

    hasInput = true;

    if (size < 0) {
      gordejchik::freeSequenceList(list);
      return 2;
    }

    int* data = nullptr;

    if (size > 0) {
      data = new (std::nothrow) int[size];
      if (!data) {
        gordejchik::freeSequenceList(list);
        return 1;
      }

      for (int i = 0; i < size; ++i) {
        if (!(std::cin >> data[i])) {
          delete[] data;
          gordejchik::freeSequenceList(list);
          return std::cin.eof() ? 7 : 2;
        }
      }

      hasElements = true;
    }

    if (!gordejchik::addSequence(list, data, size)) {
      delete[] data;
      gordejchik::freeSequenceList(list);
      return 1;
    }
  }

  if (!hasInput) {
    gordejchik::freeSequenceList(list);
    return 6;
  }

  if (!hasElements) {
    gordejchik::freeSequenceList(list);
    return 3;
  }

  gordejchik::processCharacteristic(argv[1], list);
  gordejchik::freeSequenceList(list);
  return 0;
}
