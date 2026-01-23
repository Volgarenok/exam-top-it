#include <cstring>
#include <iostream>
#include <new>

void rm(int ** sequences, size_t size)
{
  for (size_t i = 0; i < size; ++i) {
    delete[] sequences[i];
  }
  delete[] sequences;
}

void extend(int *** seq_arr, size_t s, size_t & cap)
{
  int ** temp = new int * [cap * 2];
  if (*seq_arr != nullptr) {
    for (size_t i = 0; i < s; ++i) {
      temp[i] = (*seq_arr)[i];
    }
    delete[] *seq_arr;
  }
  *seq_arr = temp;
  cap *= 2;
}

int main(int argc, char ** argv)
{
  if (argc > 1) {
    std::cerr << "Too many arguments\n";
    return 4;
  }
  if (argc < 1) {
    std::cerr << "Not enough arguments\n";
    return 4;
  }
  int ** sequences = nullptr;
  size_t n = 0;
  size_t size = 0;
  size_t capacity = 1;
  bool isPresent = false;

  while (std::cin >> n) {
    isPresent = true;
    if (std::cin.fail()) {
      std::cerr << "Reading failed\n";
      rm(sequences, size);
      return 2;
    }
    int * seq = nullptr;
    try {
      seq = new int[n];
    } catch (const std::bad_alloc &) {
      std::cerr << "Memory allocation failed\n";
      rm(sequences, size);
      return 1;
    }

    for (size_t i = 0; i < n; ++i) {
      if (!(std::cin >> seq[i])) {
        delete[] seq;
        rm(sequences, size);
        if (std::cin.eof()) {
          std::cerr << "Not enough elements\n";
          return 7;
        } else if (std::cin.fail()) {
          std::cerr << "Reading failed\n";
          return 2;
        }
      }
    }

    if (size >= capacity) {
      try {
        extend(&sequences, size, capacity);
      } catch (const std::bad_alloc &) {
        std::cerr << "Memory allocation failed\n";
        rm(sequences, size);
        return 1;
      }
    }
    sequences[size] = seq;
    ++size;
  }

  if (!isPresent) {
    std::cerr << "Input is empty\n";
    return 6;
  }

  size_t total = 0;
  for (size_t i = 0; i < size; ++i) {
    total += sequences[i][0];
  }
  if (total == 0) {
    std::cerr << "Sequences are empty\n";
    rm(sequences, size);
    return 3;
  }
  if (std::strcmp(argv[1], "size") == 0) {
    std::cout << total << "\n";
  } else if (std::strcmp(argv[1], "maxln") == 0) {
    size_t maxln = 0;
    for (size_t i = 0; i < size; ++i) {
      if (sequences[i][0] > maxln) {
        maxln = sequences[i][0];
      }
    }
    std::cout << maxln << "\n";
  }
}
