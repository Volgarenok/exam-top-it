#include <iostream>
#include <cstring>
#include <new>

namespace shigarev {

struct Sequence {
  long long* data;
  long long size;
};

int main(int argc,
         char** argv)
{
  if (argc != 2) {
    return 4;
  }

  const char* const trait = argv[1];

  if (std::strcmp(trait, "size") != 0) {
    std::cout << "<NOT SUPPORT>\n";
    return 0;
  }

  Sequence* sequences = nullptr;
  long long sequence_count = 0;

  bool has_input = false;
  bool has_elements = false;

  while (true) {
    long long length = 0;
    if (!(std::cin >> length)) {
      if (!has_input) {
        return 6;
      }
      break;
    }

    has_input = true;

    if (length < 0) {
      return 2;
    }

    Sequence sequence;
    sequence.size = length;
    sequence.data = nullptr;

    if (length > 0) {
      sequence.data =
        new (std::nothrow) long long[length];

      if (sequence.data == nullptr) {
        return 1;
      }

      long long i = 0;
      while (i < length) {
        if (!(std::cin >> sequence.data[i])) {
          return 7;
        }
        has_elements = true;
        ++i;
      }
    }

    Sequence* const new_storage =
      new (std::nothrow) Sequence[sequence_count + 1];

    if (new_storage == nullptr) {
      return 1;
    }

    long long i = 0;
    while (i < sequence_count) {
      new_storage[i] = sequences[i];
      ++i;
    }

    new_storage[sequence_count] = sequence;
    delete[] sequences;
    sequences = new_storage;
    ++sequence_count;
  }

  if (!has_elements) {
    return 3;
  }

  long long total_size = 0;

  long long i = 0;
  while (i < sequence_count) {
    total_size += sequences[i].size;
    ++i;
  }

  std::cout << total_size << "\n";
  return 0;
}

}

