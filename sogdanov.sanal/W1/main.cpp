#include <iostream>
#include <cstring>
#include <climits>

struct Sequence {
  int * data;
  int size;
};
bool isValidTrait(const char * trait) {
    return strcmp(trait, "size") == 0 || strcmp(trait, "maxln") == 0 || strcmp(trait, "minln") == 0;
}
int main(int argc, char * argv[])
{
  if (argc != 2) {
    std::cerr << "Wrong number of arguments\n";
  }
  const char * trait = argv[1];
  if (!isValidTrait(trait)) {
    std::cout << "NOT SUPPORT\n";
  }
  Sequence * sequences = nullptr;
  int seqCapacity = 0;
  int seqCount = 0;
  int totalElements = 0;
  int maxSeqLen = 0;
  int minSeqLen = INT_MAX;
  while (true) {
    int seqSize;
    if (!(std::cin >> seqSize)) {
      if (std::cin.eof()) {
         break;
      }
      if (seqCount >= seqCapacity) {
        int newCap = seqCapacity * 2;
        Sequence * tempSeq = new Sequence[newCap];
      for (int i = 0; i < seqCount; i++) {
        tempSeq[i] = sequences[i];
      }
      delete[] sequences;
      sequences = tempSeq;
      seqCapacity = newCap;
      }
    }
   Sequence& curr = sequences[seqCount];
   curr.size = seqSize;
   curr.data = nullptr;
   if (seqSize > 0) {
     curr.data = new int[seqSize];
     if (!curr.data) {
       for (int i = 0; i <= seqCount; i++) {
         delete[] sequences[i].data;
       }
       delete[] sequences;
       std::cerr << "cannot alocate memory\n";
       return 1;
     }
     totalElements += seqSize;
     if (seqSize > maxSeqLen) {
       maxSeqLen = seqSize;
     }
     if (seqSize < minSeqLen) {
       minSeqLen = seqSize;
     } else {
       minSeqLen = 0;
     }
  }
  seqCount++;
  }
  if (strcmp(trait, "size") == 0) {
    std::cout << totalElements << '\n';
  } else if (strcmp(trait, "maxln") == 0) {
    std::cout << maxSeqLen << '\n';
  } else if (strcmp(trait, "minln") == 0) {
    std::cout << minSeqLen << '\n';
  }
}

