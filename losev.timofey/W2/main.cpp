#include <iostream>
#include <fstream>
#include <cstdlib>

namespace losev {
  bool readSequence(std::istream& input, int**& seqData, size_t*& seqSizes, 
 size_t& seqCount, size_t& capacity);
  size_t calculateSize(const size_t* seqSizes, size_t seqCount);
  size_t calculateMaxLen(const size_t* seqSizes, size_t seqCount);
  double calculateMedian(int** seqData, size_t* seqSizes, size_t seqCount);
  size_t calculateEmpty(const size_t* seqSizes, size_t seqCount);
}

int main(int argc, char** argv) {
  namespace los = losev;
  
  if (argc < 3) {
    std::cerr << "Invalid command line arguments\n";
    return 4;
  }
  const char* traitStr = argv[1];
  bool supported = false;
  int traitType = 0;
  bool isSize = true;
  bool isMedian = true;
  bool isMaxlen = true;
  bool isEmpty = true;
  const char* sizeStr = "size";
  const char* medianStr = "median";
  const char* maxlenStr = "maxlen";
  const char* emptyStr = "empty";
  int i = 0;
  while (true) {
    if (traitStr[i] == '\0' || sizeStr[i] == '\0') {
      if (traitStr[i] != sizeStr[i]) isSize = false;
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
      if (traitStr[i] != medianStr[i]) isMedian = false;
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
  i = 0;
  while (true) {
    if (traitStr[i] == '\0' || emptyStr[i] == '\0') {
      if (traitStr[i] != emptyStr[i]) isEmpty = false;
      break;
    }
    if (traitStr[i] != emptyStr[i]) {
      isEmpty = false;
      break;
    }
    i++;
  }
  if (isSize) {
    supported = true;
    traitType = 1;
  } else if (isMedian) {
    supported = true;
    traitType = 2;
  } else if (isMaxlen) {
    supported = true;
    traitType = 3;
  } else if (isEmpty) {
    supported = true;
    traitType = 4;
  }
  if (!supported) {
    std::cerr << "<NOT SUPPORT>\n";
    return 5;
  }
  const char* outputFile = argv[2];
  std::ofstream output(outputFile);
  if (!output.is_open()) {
    std::cerr << "Failed to open output file\n";
    return 11;
  }
  return 0;
}

bool losev::readSequence(std::istream& input, int**& seqData, size_t*& seqSizes,
 size_t& seqCount, size_t& capacity) {
  int length = 0;
  if (!(input >> length)) {
    if (input.eof()) {
      return false;
    }
    return false;
  }
  
  if (length < 0) {
    return false;
  }
  
  if (seqCount >= capacity) {
    size_t newCapacity = capacity * 2;
    int** newData = new int*[newCapacity];
    size_t* newSizes = new size_t[newCapacity];
    
    for (size_t i = 0; i < seqCount; ++i) {
      newData[i] = seqData[i];
      newSizes[i] = seqSizes[i];
    }
    
    delete[] seqData;
    delete[] seqSizes;
    
    seqData = newData;
    seqSizes = newSizes;
    capacity = newCapacity;
  }
  
  int* currentSeq = nullptr;
  if (length > 0) {
    currentSeq = new int[length];
    for (int i = 0; i < length; ++i) {
      if (!(input >> currentSeq[i])) {
        delete[] currentSeq;
        return false;
      }
    }
  }
  
  seqData[seqCount] = currentSeq;
  seqSizes[seqCount] = static_cast<size_t>(length);
  seqCount++;
  
  return true;
}
