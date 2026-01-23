#include <iostream>
#include <cstring>
namespace gordejchik
{
  struct Sequence
  {
    int *data;
    int size;
  };

  struct SequenceList
  {
    Sequence *sequences;
    int count;
    int capacity;
  };

  void freeSequenceList(SequenceList &list)
  {
    for (int i = 0; i < list.count; ++i) {
      delete[] list.sequences[i].data;
    }
    delete[] list.sequences;
  }
  
  bool addSequence(SequenceList &list, int *data, int size)
  {
    if (list.count >= list.capacity) {
      int newCapacity = list.capacity * 2;
      Sequence *newSequences = new (std::nothrow) Sequence[newCapacity];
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
    return 1;
  }
  
  int getTotalSize(const SequenceList &list)
  {
    int total = 0;
    for (int i = 0; i < list.count; ++i) {
      total += list.sequences[i].size;
    }
    return total;
  }
  
  int getMaxLength(const SequenceList &list)
  {
    int maxLen = 0;
    for (int i = 0; i < list.count; ++i) {
      if (list.sequences[i].size > maxLen) {
        maxLen = list.sequences[i].size;
      }
    }
    return maxLen;
  }
  
  int getMinLength(const SequenceList &list)
  {
    int minLen = list.sequences[0].size;
    for (int i = 1; i < list.count; ++i) {
      if (list.sequences[i].size < minLen) {
        minLen = list.sequences[i].size;
      }
    }
    return minLen;
  }
   
  void printMaxSequence(const SequenceList &list)
  {
    int maxLen = 0;
    int maxIdx = 0;
    for (int i = 0; i < list.count; ++i) {
      if (list.sequences[i].size > maxLen) {
        maxLen = list.sequences[i].size;
        maxIdx = i;
      }
    }
    std::cout << maxLen;
    for (int i = 0; i < maxLen; ++i) {
      std::cout << " " << list.sequences[maxIdx].data[i];
    }
    std::cout << "\n";
  }
  
  void printMinSequence(const SequenceList &list)
  {
    int minLen = list.sequences[0].size;
    int minIdx = 0;
    for (int i = 1; i < list.count; ++i) {
      if (list.sequences[i].size < minLen) {
        minLen = list.sequences[i].size;
        minIdx = i;
      }
    }
    std::cout << minLen;
    for (int i = 0; i < minLen; ++i) {
      std::cout << " " << list.sequences[minIdx].data[i];
    }
    std::cout << "\n";
  }
  
  int countNegative(const SequenceList &list)
  {
    int count = 0;
    for (int i = 0; i < list.count; ++i) {
      for (int j = 0; j < list.sequences[i].size; ++j) {
        if (list.sequences[i].data[j] < 0) {
          ++count;
        }
      }
    }
    return count;
  }
  
  void processCharacteristic(const char *trait, const SequenceList &list)
  {
  if (std::strcmp(trait, "size") == 0) {
      std::cout << getTotalSize(list) << "\n";
    } else if (std::strcmp(trait, "maxln") == 0) {
      std::cout << getMaxLength(list) << "\n";
    }  else if (std::strcmp(trait, "minln") == 0) {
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
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
  	std::cerr << "Error - incorrect number of arguments\n";
  	return 4;
  }

  gordejchik::SequenceList list;
  list.capacity = 4;
  list.count = 0;
  list.sequences = new (std::nothrow) gordejchik::Sequence[list.capacity];
  if (!list.sequences) {
    std::cerr << "Error: memory allocation failed\n";
    return 1;
  }
  
  bool hasInput = false;
  bool hasElements = false;
  while (std::cin) {
    int size = 0;
    if (!(std::cin >> size)) {
      if (std::cin.eof()) {
        break;
      }
      std::cerr << "Error: failed to read number\n";
      gordejchik::freeSequenceList(list);
      return 2;
    }

    hasInput = true;

    if (size < 0) {
      std::cerr << "Error: negative sequence size\n";
      gordejchik::freeSequenceList(list);
      return 2;
    }

    int *data = nullptr;
    if (size > 0) {
      data = new (std::nothrow) int[size];
      if (!data) {
        std::cerr << "Error: memory allocation failed\n";
        gordejchik::freeSequenceList(list);
        return 1;
      }

      for (int i = 0; i < size; ++i) {
        if (!(std::cin >> data[i])) {
          if (std::cin.eof()) {
            std::cerr << "Error: unexpected end of input\n";
            delete[] data;
            gordejchik::freeSequenceList(list);
            return 7;
          }
          std::cerr << "Error: failed to read number\n";
          delete[] data;
          gordejchik::freeSequenceList(list);
          return 2;
        }
      }
      hasElements = true;
    } else {
      data = new (std::nothrow) int[1];
      if (!data) {
        std::cerr << "Error: memory allocation failed\n";
        gordejchik::freeSequenceList(list);
        return 1;
      }
    }

    if (!gordejchik::addSequence(list, data, size)) {
      std::cerr << "Error: memory allocation failed\n";
      delete[] data;
      gordejchik::freeSequenceList(list);
      return 1;
    }    
  }

  if (!hasInput) {
    std::cerr << "Error: empty input\n";
    gordejchik::freeSequenceList(list);
    return 6;
  }

  if (!hasElements) {
    std::cerr << "Error: no elements\n";
    gordejchik::freeSequenceList(list);
    return 3;
  }
  
  gordejchik::processCharacteristic(argv[1], list);

  gordejchik::freeSequenceList(list);
  return 0;
}
