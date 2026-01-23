#include <cstring>
#include <iostream>

namespace kitserov
{
  void dataDelete(int** data, size_t size);
  void traitOutput(char* argv, int** data, size_t* lineSizes, size_t dataSize);
  size_t totalSize(size_t* lineSizes, size_t dataSize);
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
  if (std::cin.fail()) {
    std::cerr << "unsucces read count line\n";
    return 2;
  }
  int* line = nullptr;
  while (!std::cin.eof()) {
    try {
      line = new int[countLine];
    } catch (...) {
      std::cerr << "bad allocation memory\n";
      dataDelete(data, dataSize);
      return 1;
    }
    for (size_t i = 0; i < countLine; i++) {
      std::cin >> line[i];
      if (std::cin.fail()) {
        std::cerr << "unsucces read number\n";
        delete[] line;
        dataDelete(data, dataSize);
        return 2;
      }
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
  }
  if (dataSize == 0) {
    std::cerr << "no one element";
    return 3;
  }
  traitOutput(argv[1], data, lineSizes, dataSize);
  dataDelete(data, dataSize);
  delete[] lineSizes;
  return 0;
}

void kitserov::dataDelete(int** data, size_t size)
{
  for (size_t i = 0; i < size; i++) {
    delete[] data[i];
  }
  delete[] data;
}

void kitserov::traitOutput(char* argv, int** data, size_t* lineSizes, size_t dataSize)
{
  if (strcmp(argv, "size") == 0) {
    std::cout << totalSize(lineSizes, dataSize) << '\n';
  }
}

size_t kitserov::totalSize(size_t* lineSizes, size_t dataSize)
{
  size_t result = 0; 
  for (size_t i = 0; i < dataSize; i++) {
    result += lineSizes[i];
  }
  return result;
}
