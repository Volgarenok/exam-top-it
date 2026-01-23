#include <iostream>
#include <climits>
struct MaxSequence {
  int* data;
  size_t size;
};
struct MinSequence {
  int* data;
  size_t size;
};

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
  int allSum = 0;
  size_t totalSize = 0;
  size_t negativeCount = 0;
  size_t positiveCount = 0;
  size_t emptySequences = 0;
  size_t maxLength = 0;
  size_t minLength = ULLONG_MAX;
  int sum_negative = 0;
  int sum_positive = 0;
  size_t dob = 0;
  bool notEmpty = false;
  bool hasSequence = false;
  size_t size = 0;
  while (std::cin >> size) {
    hasSequence = true;
    if (size == 0) {
      emptySequences++;
    } else {
      notEmpty = true;
    }
    int * array = nullptr;
    try {
      array = new int[size];
    } catch (...){
      return 1;
    }
    int a = 0;
    for (size_t i = 0; i < size; ++i) {
      int sum = 0;
      if (!(std::cin >> a)) {
        delete[] array;
        if (std::cin.eof()) {
          return 7;
        } else {
          return 2;
        }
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
      if (sum > 61) {
        dob++;
      }
      allSum += sum;
    }
    if (maxLength < size) {
        maxLength = size;
    }
    if (minLength > size & size != 0) {
        minLength = size;
    }
    totalSize += size;
    delete[] array;
  }
   if (!(std::cin.eof())) {
    std::cerr << "bad input";
    return 2;
  }
  if (!hasSequence) {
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
  } else if (trait == "sum-negative") {
    std::cout << sum_negative << "\n";
  } else if (trait == "sum-positive") {
    std::cout << sum_positive << "\n";
  } else if (trait == "dobsov") {
    std::cout << dob << "\n";
  }
  return 0;
}
