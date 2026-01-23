#include <iostream>

void rm(int ** sequences, int size)
{
  for (size_t i = 0; i < size; ++i) {
    delete[] sequences[i];
  }
  delete[] sequences;
}

int main(int argc, char ** argv)
{
  int ** sequences = nullptr;
  size_t n = 0;
  size_t size = 0;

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
  }
}
