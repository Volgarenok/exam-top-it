#include <cstring>
#include <iostream>
#include <stdexcept>

namespace kitserov
{
  void dataDelete(int** data, size_t size);
  int traitOutput(char* argv, int** data, size_t* lineSizes, size_t dataSize);
  size_t totalSize(size_t* lineSizes, size_t dataSize);
  int* minseq(int** data, size_t* lineSizes, size_t dataSize, size_t& lineSize);
  int dataSum(int** data, size_t* lineSizes, size_t dataSize);
}

int main(int argc, char* argv[])
{
  using namespace kitserov;
  if (argc != 2) {
    std::cerr << "incorrect arguments\n";
    return 4;
  }
  int** data = nullptr;
  size_t dataSize = 0;
  size_t* lineSizes = nullptr;
  size_t countLine = 0;
  std::cin >> countLine;
  if (std::cin.fail() && !std::cin.eof()) {
    std::cerr << "unsucces read count line\n";
    return 2;
  }
  
  int* line = nullptr;
  bool insufficientElements = false;
  while (!std::cin.eof()) {
    if (countLine == 0) {
      insufficientElements = true;
    }
    try {
      line = new int[countLine];
    } catch (...) {
      std::cerr << "bad allocation memory\n";
      dataDelete(data, dataSize);
      delete[] lineSizes;
      return 1;
    }
    size_t actuallyRead = 0;
    for (size_t i = 0; i < countLine; i++) {
      std::cin >> line[i];
      if (std::cin.fail()) {
        if (std::cin.eof()) {
          insufficientElements = true;
          delete[] line;
          break;
        } else {
          std::cerr << "unsucces read number\n";
          delete[] line;
          dataDelete(data, dataSize);
          return 2;
        }
      }
      actuallyRead++;
    }
    if (actuallyRead != countLine) {
      insufficientElements = true;
      delete[] line;
      break;
    }
    try {
      int** temp = new int*[dataSize + 1];
      for (size_t i = 0; i < dataSize; i++) {
        temp[i] = data[i];
      }
      temp[dataSize] = line;
      delete[] data;
      data = temp;

      size_t* tempSizes = new size_t[dataSize + 1];
      for (size_t i = 0; i < dataSize; i++) {
        tempSizes[i] = lineSizes[i];
      }
      tempSizes[dataSize] = countLine;
      delete[] lineSizes;
      lineSizes = tempSizes;
      dataSize++;
    } catch (...) {
      std::cerr << "bad allocation memory\n";
      delete[] line;
      delete[] lineSizes;
      dataDelete(data, dataSize);
      return 1;
    }
    std::cin >> countLine;
    if (std::cin.fail() && !std::cin.eof()) {
      std::cerr << "unsucces read count line\n";
      return 2;
    }
  }
  if (insufficientElements) {
    std::cerr << "insufficient elements in sequence\n";
    dataDelete(data, dataSize);
    delete[] lineSizes;
    return 7;
  }
  if (dataSize == 0) {
    std::cerr << "input emty\n";
    return 6;
  }
  if (totalSize(lineSizes, dataSize) == 0) {
    std::cerr << "no data\n";
    return 3;
  }
  int indexReturn = traitOutput(argv[1], data, lineSizes, dataSize);
  dataDelete(data, dataSize);
  delete[] lineSizes;
  return indexReturn;
}

void kitserov::dataDelete(int** data, size_t size)
{
  for (size_t i = 0; i < size; i++) {
    delete[] data[i];
  }
  delete[] data;
}

int kitserov::traitOutput(char* argv, int** data, size_t* lineSizes, size_t dataSize)
{
  if (strcmp(argv, "size") == 0) {
    std::cout << "size: " << totalSize(lineSizes, dataSize) << '\n';
    return 0;
  }
  if (strcmp(argv, "minseq") == 0) {
    size_t lineSize = 0;
    int* line = minseq(data, lineSizes, dataSize, lineSize);
    std::cout << "minseq: " << lineSize << " elements:";
    for (size_t i = 0; i < lineSize; i++) {
      std::cout << " " << line[i];
    }
    std::cout << '\n';
    return 0;
  }
  if (strcmp(argv, "average") == 0) {
    int sum = 0;
    try {
      sum = dataSum(data, lineSizes, dataSize);
      std::cout << "Average: " << sum / totalSize(lineSizes, dataSize) << '\n';
    } catch (...) {
      std::cout << "Average impossible";
    }
    return 0;
  }
  if (strcmp(argv, "all") == 0) {
    std::cout << "size: " << totalSize(lineSizes, dataSize) << '\n';
    size_t lineSize = 0;
    int* line = minseq(data, lineSizes, dataSize, lineSize);
    std::cout << "minseq: " << lineSize << " elements:";
    for (size_t i = 0; i < lineSize; i++) {
      std::cout << " " << line[i];
    }
    std::cout << '\n';
    int sum = 0;
    try {
      sum = dataSum(data, lineSizes, dataSize);
      std::cout << "Average: " << sum / totalSize(lineSizes, dataSize) << '\n';
    } catch (...) {
      std::cout << "Average impossible";
    }
    return 0;
  }
  std::cout << "<NOT SUPPORT>";
  return 5;
}

size_t kitserov::totalSize(size_t* lineSizes, size_t dataSize)
{
  size_t result = 0; 
  for (size_t i = 0; i < dataSize; i++) {
    result += lineSizes[i];
  }
  return result;
}

int* kitserov::minseq(int** data, size_t* lineSizes, size_t dataSize, size_t& lineSize)
{
  if (dataSize == 0) {
    lineSize = 0;
    return nullptr;
  }
  size_t index = 0;
  size_t min = lineSizes[0];
  lineSize = 0;
  for (size_t i = 1; i < dataSize; i++) {
    if (min > lineSizes[i]) {
      min = lineSizes[i];
      index = i;
    }
  }
  lineSize = min;
  return data[index];
}

int kitserov::dataSum(int** data, size_t* lineSizes, size_t dataSize)
{
  int result = 0;
  if (!data || !lineSizes || dataSize == 0) {
    throw std::invalid_argument("Empty data or null pointers");
  }
  for (size_t i = 0; i < dataSize; i++) {
    if (!data[i]) {
      continue;
    }
    for (size_t j = 0; j < lineSizes[i]; j++) {
      result += data[i][j];
    }
  }
  return result;
}
