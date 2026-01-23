#include <iostream>
#include <climits>
int main(int argc, char ** argv)
{
  if (argc != 2) {
    std::cerr << "incorrect data\n";
    return 4;
  }
  const char * trait = argv[1];
  if (trait != "size" && trait != "negative" && trait != "positive" &&
      trait != "maxln" && trait != "minln" && trait != "empty") {
    std::cout << "<NOT SUPPORT>\n";
    return 5;
  }
  int sum = 0;
  size_t totalSize = 0;
  size_t negativeCount = 0;
  size_t positiveCount = 0;
  size_t emptySequences = 0;
  size_t maxLength = 0;
  size_t minLength = ULLONG_MAX;
  int sum_negative = 0;
  int sum_positive = 0;
  bool notEmpty = false;
  bool hasSequence = false;
  size_t size = 0;
  while (std::cin >> size) {
    hasSequence = true;
    if (size == 0) {
      emptySequences++;
    } else if (size != 0) {
      notEmpty = true;
    }
    int * array = nullptr;
    try {
      array = new int[size];
    } catch (...){
      delete[] array;
      return 1;
    }
    int a = 0;
    for (size_t i = 0; i < size; ++i) {
      if (!(std::cin >> a)) {
        delete[] array;
        return 2;
      }
      sum += a;
      array[i] = a;
      if (a > 0) {
        positiveCount++;
        sum_positive += a;
      } else if (a < 0) {
        negativeCount++;
        sum_negative += a;
      }
    }
    if (maxLength < size) {
        maxLength = size;
    }
    if (minLength > size) {
        minLength = size;
    }
    totalSize += size;
    delete[] array;
  }
   if (!(std::cin.eof())) {
    std::cerr << "bad input";
    return 2;
  }
  if (!hasSequence) { // проверка пустого ввода
    std::cerr << "Empty input\n";
    return 6;
  }
  if (!notEmpty) {
    std::cerr << "No elements in sequences\n";
    return 3;
  }
  if (trait == "size") {
    std::cout << totalSize << "\n";
  } else if (trait == "negative") {
    std::cout << negativeCount << "\n";
  } else if (trait == "positive") {
    std::cout << positiveCount << "\n";
  } else if (trait == "maxln") {
    std::cout << maxLength << "\n";
  } else if (trait == "minln") {
    std::cout << minLength << "\n";
  } else if (trait == "empty") {
    std::cout << emptySequences << "\n";
  }
  return 0;
}
