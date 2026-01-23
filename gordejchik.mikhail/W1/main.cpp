#include <iostream>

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
    
  return 0;
  }
}
