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

int main(int argc, char *argv[]) {
  if (argc != 2) {
  	std::cerr << "Error - incorrect number of arguments\n";
  	return 4;
  }
  return 0;
}
