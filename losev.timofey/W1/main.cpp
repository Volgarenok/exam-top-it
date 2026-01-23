#include <iostream>

namespace losev {

}

int main (int argc, char **argv)
{
  if (argc != 2) {
    std::cerr << "Invalid command line arguments\n";
    return 4;
  }
  const char* traitStr = argv[1];
  bool supported = false;
  int traitType = 0;
  bool isSize = true;
  bool isMedian = true;
  bool isMaxlen = true;
  const char* sizeStr = "size";
  const char* medianStr = "median";
  const char* maxlenStr = "maxlen";
  int i = 0;
  while (true) {
    if (traitStr[i] == '\0' || sizeStr[i] == '\0') {
      if (traitStr[i] != sizeStr[i]) {
        isSize = false;
      }
      break;
    }
    if (traitStr[i] != sizeStr[i]) {
      isSize = false;
      break;
    }
    i++;
  }
  i = 0;
  while (true) {
    if (traitStr[i] == '\0' || medianStr[i] == '\0') {
      if (traitStr[i] != medianStr[i]) {
        isMedian = false;
      }
      break;
    }
    if (traitStr[i] != medianStr[i]) {
      isMedian = false;
      break;
    }
    i++;
  }
  i = 0;
  while (true) {
    if (traitStr[i] == '\0' || maxlenStr[i] == '\0') {
      if (traitStr[i] != maxlenStr[i]) isMaxlen = false;
      break;
    }
    if (traitStr[i] != maxlenStr[i]) {
      isMaxlen = false;
      break;
    }
    i++;
  }
  if (isSize) {
    supported = true;
    traitType = 1;
    std::cout << "Characteristic: size\n";
  } else if (isMedian) {
    supported = true;
    traitType = 2;
    std::cout << "Characteristic: median\n";
  } else if (isMaxlen) {
    supported = true;
    traitType = 3;
    std::cout << "Characteristic: maxlen\n";
  }
  if (!supported) {
    std::cout << "<NOT SUPPORT>\n";
    return 5;
  }
  const size_t initialCapacity = 10;
  int** seqData = nullptr;
  size_t* seqSizes = nullptr;
  size_t seqCount = 0;
  size_t capacity = initialCapacity;
  seqData = new int*[initialCapacity];
  seqSizes = new size_t[initialCapacity];
  if (seqData == nullptr || seqSizes == nullptr) {
    std::cerr << "Failed to allocate memory\n";
    if (seqData != nullptr) delete[] seqData;
    if (seqSizes != nullptr) delete[] seqSizes;
    return 1;
  }
  std::cout << "Memory allocated for " << initialCapacity << " sequences\n";
  return 0;
}
