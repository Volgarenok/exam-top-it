#include <iostream>

namespace kitserov
{
  void dataDelete(int* data[], size_t size);
}

int main(int argc, char* argv[])
{
  using namespace kitserov;
  if (argc != 2) {
    std::cerr << "incorrect arguments\n";
    return 4;
  }
  int* data[] = {};
  size_t dataSize = 0;
  size_t countLine = 0;
  std::cin >> countLine;
  if (std::cin.fail()) {
    std::cerr << "unsucces read count line\n";
    return 2;
  }
  while (!std::cin.eof()) {
    int* line = nullptr;
    try {
      line = new int[countLine];
    } catch (...) {
      std::cerr << "bad allocation memory\n";
      dataDelete(data, dataSize);
      return 1;
    }
    dataSize++;
    for (size_t i = 0; i < countLine; i++) {
      std::cin >> line[i];
      if (std::cin.fail()) {
        std::cerr << "unsucces read number\n";
        dataDelete(data, dataSize);
        return 2;
      }
    }
    std::cin >> countLine;
  }
  dataDelete(data, dataSize);
}

void kitserov::dataDelete(int* data[], size_t size)
{
  for (size_t i = 0; i < size; i++) {
    delete[] data[i];
  }
}
