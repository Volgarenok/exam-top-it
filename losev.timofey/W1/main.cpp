#include <iostream>

namespace losev {
  bool readSequence(int**& seqData, size_t*& seqSizes, size_t& seqCount, size_t& capacity);
  size_t calculateSize(const size_t* seqSizes, size_t seqCount);
  size_t calculateMaxLen(const size_t* seqSizes, size_t seqCount);
  double calculateMedian(int** seqData, size_t* seqSizes, size_t seqCount);
  size_t calculateEmpty(const size_t* seqSizes, size_t seqCount);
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
  const char* emptyStr = "empty"; 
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
  i = 0;
  bool isEmpty = true;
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
  const size_t initialCapacity = 10;
  int** seqData = nullptr;
  size_t* seqSizes = nullptr;
  size_t seqCount = 0;
  size_t capacity = initialCapacity;
  seqData = new int*[initialCapacity];
  seqSizes = new size_t[initialCapacity];
  bool anyElements = false;
  bool readSuccess = true;
  while (readSuccess) {
    readSuccess = losev::readSequence(seqData, seqSizes, seqCount, capacity);

    if (readSuccess && seqCount > 0 && seqSizes[seqCount - 1] > 0) {
      anyElements = true;
    }
  }
  if (!std::cin.eof() && std::cin.fail()) {
    for (size_t i = 0; i < seqCount; ++i) {
      delete[] seqData[i];
    }
    delete[] seqData;
    delete[] seqSizes;
    std::cerr << "Failed to read number\n";
    return 2;
  }
  if (seqCount == 0) {
    delete[] seqData;
    delete[] seqSizes;
    std::cerr << "No data\n";
    return 6;
  }
  if (!anyElements) {
    for (size_t i = 0; i < seqCount; ++i) {
      delete[] seqData[i];
    }
    delete[] seqData;
    delete[] seqSizes;
    std::cerr << "No elements\n";
    return 3;
  }
  if (traitType == 1) {
    std::cout << losev::calculateSize(seqSizes, seqCount) << "\n";
  } else if (traitType == 2) {
    std::cout << losev::calculateMedian(seqData, seqSizes, seqCount) << "\n";
  } else if (traitType == 3) {
    std::cout << losev::calculateMaxLen(seqSizes, seqCount) << "\n";
  } else if (traitType == 4) {  // ДОБАВИТЬ ЭТОТ БЛОК
    std::cout << losev::calculateEmpty(seqSizes, seqCount) << "\n";
  }
  for (size_t i = 0; i < seqCount; ++i) {
    delete[] seqData[i];
  }
  delete[] seqData;
  delete[] seqSizes;
  return 0;
}

bool losev::readSequence(int**& seqData, size_t*& seqSizes, size_t& seqCount, size_t& capacity) {
  int length = 0;
  if (!(std::cin >> length)) {
    if (std::cin.eof()) {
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
      if (!(std::cin >> currentSeq[i])) {
        delete[] currentSeq;
        return false;
      }
    }
  } else {
    currentSeq = nullptr;
  }
  seqData[seqCount] = currentSeq;
  seqSizes[seqCount] = static_cast<size_t>(length);
  seqCount++;
  return true;
}
size_t losev::calculateSize(const size_t* seqSizes, size_t seqCount) {
  size_t total = 0;
  for (size_t i = 0; i < seqCount; ++i) {
    total += seqSizes[i];
  }
  return total;
}
size_t losev::calculateMaxLen(const size_t* seqSizes, size_t seqCount) {
  size_t maxLen = 0;
  for (size_t i = 0; i < seqCount; ++i) {
    if (seqSizes[i] > maxLen) {
      maxLen = seqSizes[i];
    }
  }
  return maxLen;
}
double losev::calculateMedian(int** seqData, size_t* seqSizes, size_t seqCount) {
  size_t totalElements = 0;
  for (size_t i = 0; i < seqCount; ++i) {
    totalElements += seqSizes[i];
  }
  if (totalElements == 0) {
    return 0.0;
  }
  int* allElements = new int[totalElements];
  size_t pos = 0;
  for (size_t i = 0; i < seqCount; ++i) {
    for (size_t j = 0; j < seqSizes[i]; ++j) {
      allElements[pos] = seqData[i][j];
      ++pos;
    }
  }
  for (size_t i = 0; i < totalElements - 1; ++i) {
    for (size_t j = 0; j < totalElements - i - 1; ++j) {
      if (allElements[j] > allElements[j + 1]) {
        int temp = allElements[j];
        allElements[j] = allElements[j + 1];
        allElements[j + 1] = temp;
      }
    }
  }
  double median;
  if (totalElements % 2 == 0) {
    median = (static_cast< double >(allElements[totalElements / 2 - 1]) +
 static_cast< double >(allElements[totalElements / 2])) / 2.0;
  } else {
    median = static_cast< double >(allElements[totalElements / 2]);
  }
  delete[] allElements;
  return median;
}
size_t losev::calculateEmpty(const size_t* seqSizes, size_t seqCount) {
  size_t emptyCount = 0;
  for (size_t i = 0; i < seqCount; ++i) {
    if (seqSizes[i] == 0) {
      emptyCount++;
    }
  }
  return emptyCount;
}
