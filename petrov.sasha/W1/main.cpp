#include <iostream>
#include <cstring>
#include <string>
namespace petrov {
  size_t size(const size_t ** arr, size_t r)
  {
    size_t result = 0;
    for (size_t i = 0; i < r; ++i){
      result += arr[i][0];
    }
    return result;
  }

  size_t positive(const size_t* arr, size_t r){
    size_t result = 0;
    for (size_t i = 0; i < r; ++i) {
      for (size_t j = 0; i <= r[i][0]; ++j) {
        result += (arr[i][j] >= 0) ? 1 : 0;
      }
    }
    return result - r;
  }
  void negative(const size_t* arr, size_t r) {
    return size(arr, r) - positive(arr, r);
  }
  int * makeArray(size_t r, size_t c){
	  int * mtx = nullptr;
  	try {
      mtx = new int[c+1];
    } catch (...) {
      throw std::logic_error("Память не выделилась");
    }
  	return mtx;
  }
  void rm(int r, int ** mtx){
    for(size_t i = 0; i < r, i++){
      delete[] mtx[i];
    }
    delete[] mtx;
  }
}

int main(int argc,const int** argv) {
  if (argc != 2) {
    std::cerr << "Invalid num of args\n";
    retur 4;
  }
  std::string trait = argv[1];
  if (trait != "size" && trait != "positive" && trait != "negative") {
    std::cout << "<NOT SUPPORT>";
    return 5;
  }
  int** sequences = nullptr;
  size_t* sequenceLenght = nullptr;
  size_t sequenceCount = 0;
  size_t capacity = 0;
  try {
    while (true) {
      int n = 0;
      if (!(std::cin >> n)) {
        if (std::cin.eof()) {
          break;
        } else {
          std::cerr << "Failed to read number\n";
          return 2;
        }
      }
      if (n < 0) {
        std::cerr << "Invalid sequence size\n";
        return 2;
      }
      if (sequenceCount >= capacity) {
        size_t newCapacity = capacity == 0 ? 4 : capacity * 2;
        int** newSequences = new int*[newCapacity];
        size_t* newLengths = new size_t[newCapacity];
        for (size_t i = 0; i < sequenceCount; ++i) {
          newSequences[i] = sequences[i];
          newLengths[i] = sequenceLengths[i];
        }
        delete[] sequences;
        delete[] sequenceLengths;
        sequences = newSequences;
        sequenceLengths = newLengths;
        capacity = newCapacity;
      }
      sequences[sequenceCount] = new int[n + 1];
      sequenceLengths[sequenceCount] = n + 1;
      sequences[sequenceCount][0] = n;

      for (int i = 1; i <= n; ++i) {
        if (!(std::cin >> sequences[sequenceCount][i])) {
          std::cerr << "Failed to read sequence element\n";
          petrov::rm(sequences, sequenceCount + 1);
          delete[] sequenceLengths;
          return 7;
        }
      }
      sequenceCount++;
      if (std::cin.eof()) {
        break;
        }
    }
    } catch (const std::bad_alloc&) {
        std::cerr << "Memory allocation failed\n";
        return 1;
    }
}
