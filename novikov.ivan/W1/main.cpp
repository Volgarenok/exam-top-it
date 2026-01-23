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
  for (size_t i = 0; i < s; ++i) {
    temp[i] = (*seq_arr)[i];
  }
  delete[] *seq_arr;
  *seq_arr = temp;
  cap *= 2;
}

int main(int argc, char ** argv)
{
  int ** sequences = nullptr;
  size_t n = 0;
  size_t size = 0;
  size_t capacity = 1;

  while (std::cin >> n) {
    int * seq = nullptr;
    try {
      seq = new int[n];
    } catch (const std::bad_alloc &) {
      std::cerr << "Memory allocation failed\n";
      rm(sequences, size);
      return 1;
    }

    for (size_t i = 0; i < n; ++i) {
      std::cin >> seq[i];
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
  }
}
