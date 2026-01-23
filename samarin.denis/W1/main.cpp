#include <iostream>
#include <cstring>
#include <algorithm>
#include <cmath>
#include <new>

const int ERR_MEMORY = 1;
const int ERR_BAD_NUM = 2;
const int ERR_ONLY_EMPTY = 3;
const int ERR_ARGS = 4;
const int ERR_BAD_TRAIT = 5;
const int ERR_EMPTY_INPUT = 6;
const int ERR_INCOMPLETE = 7;

SequencesData readAllSequences()

struct SequencesData {
  int** data;
  int* sizes;
  int count;
};

int main(int argc, char* argv[]) {
  if (argc != 2) {
    std::cerr << "Error: Invalid command line arguments" << std::endl;
    return ERR_ARGS;
  }

  const char* trait = argv[1];

  SequencesData data = readAllSequences();
}

void exitWithError(int code) {
  const char* msg = nullptr;
  switch (code) {
    case ERR_MEMORY: msg = "Error: Failed to allocate memory"; break;
    case ERR_BAD_NUM: msg = "Error: Failed to recognize number"; break;
    case ERR_ONLY_EMPTY: msg = "Error: No elements (only empty sequences)"; break;
    case ERR_ARGS: msg = "Error: Invalid command line arguments"; break;
    case ERR_BAD_TRAIT: msg = "Error: Trait not supported"; break;
    case ERR_EMPTY_INPUT: msg = "Error: Empty input"; break;
    case ERR_INCOMPLETE: msg = "Error: Incomplete sequence (not enough elements)"; break;
  }
  if (msg) {
    std::cerr << msg << std::endl;
  }
  exit(code);
}

SequencesData readAllSequences() {
  int capacity = 0;
  int count = 0;
  int** sequences = nullptr;
  int* sizes = nullptr;

  bool read_anything = false;

  while (true) {
    int n;
    std::cin >> n;

    if (std::cin.fail()) {

      if (std::cin.eof()) {
        if (!read_anything) {

          delete[] sequences;
          delete[] sizes;
          exitWithError(ERR_EMPTY_INPUT);
        } else {
          break;
        }
      } else {
        delete[] sequences;
        delete[] sizes;
        exitWithError(ERR_BAD_NUM);
      }
    }
    read_anything = true;

    if (n < 0) {
        delete[] sequences;
        delete[] sizes;
        exitWithError(ERR_BAD_NUM);
    }

    if (count == capacity) {
      int new_capacity = (capacity == 0) ? 1 : capacity * 2;
      int** new_sequences = new (std::nothrow) int*[new_capacity];
      int* new_sizes = new (std::nothrow) int[new_capacity];
      if (!new_sequences || !new_sizes) {
        delete[] sequences;
        delete[] sizes;
        delete[] new_sequences;
        delete[] new_sizes;
        exitWithError(ERR_MEMORY);
      }

      for (int i = 0; i < count; ++i) {
        new_sequences[i] = sequences[i];
        new_sizes[i] = sizes[i];
      }

      delete[] sequences;
      delete[] sizes;

      sequences = new_sequences;
      sizes = new_sizes;
      capacity = new_capacity;
    }

    int* current_sequence = new (std::nothrow) int[n];
    if (n > 0 && !current_sequence) {
       delete[] sequences;
       delete[] sizes;
       exitWithError(ERR_MEMORY);
    }

    // Чтение элементов
    for (int i = 0; i < n; ++i) {
      std::cin >> current_sequence[i];
      if (std::cin.fail()) {
        delete[] current_sequence;
        delete[] sequences;
        delete[] sizes;
        if (std::cin.eof()) {
            exitWithError(ERR_INCOMPLETE);
        } else {
            exitWithError(ERR_BAD_NUM);
        }
      }
    }

    sequences[count] = current_sequence;
    sizes[count] = n;
    ++count;
  }

  SequencesData result;
  result.data = sequences;
  result.sizes = sizes;
  result.count = count;
  return result;
}
