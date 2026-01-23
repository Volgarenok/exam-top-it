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

  const bool supported =
    std::strcmp(trait, "size") == 0 ||
    std::strcmp(trait, "negative") == 0 ||
    std::strcmp(trait, "positive") == 0 ||
    std::strcmp(trait, "sum-negative") == 0 ||
    std::strcmp(trait, "sum-positive") == 0 ||
    std::strcmp(trait, "empty") == 0 ||
    std::strcmp(trait, "maxln") == 0 ||
    std::strcmp(trait, "minln") == 0 ||
    std::strcmp(trait, "maxseq") == 0 ||
    std::strcmp(trait, "minseq") == 0;

  if (!supported) {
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
  long long negative = 0;
  long long positive = 0;
  long long sum_negative = 0;
  long long sum_positive = 0;
  long long empty = 0;

  long long maxln = -1;
  long long minln = -1;
  long long max_index = -1;
  long long min_index = -1;

  long long s = 0;
  while (s < sequence_count) {
    const Sequence& seq = sequences[s];

    if (seq.size == 0) {
      ++empty;
    }

    if (maxln < 0 || seq.size > maxln) {
      maxln = seq.size;
      max_index = s;
    }

    if (minln < 0 || seq.size < minln) {
      minln = seq.size;
      min_index = s;
    }

    long long i = 0;
    while (i < seq.size) {
      const long long v = seq.data[i];
      ++total_size;

      if (v < 0) {
        ++negative;
        sum_negative += v;
      }

      if (v > 0) {
        ++positive;
        sum_positive += v;
      }

      ++i;
    }

    ++s;
  }

  if (std::strcmp(trait, "size") == 0) {
    std::cout << total_size << "\n";
  } else if (std::strcmp(trait, "negative") == 0) {
    std::cout << negative << "\n";
  } else if (std::strcmp(trait, "positive") == 0) {
    std::cout << positive << "\n";
  } else if (std::strcmp(trait, "sum-negative") == 0) {
    std::cout << sum_negative << "\n";
  } else if (std::strcmp(trait, "sum-positive") == 0) {
    std::cout << sum_positive << "\n";
  } else if (std::strcmp(trait, "empty") == 0) {
    std::cout << empty << "\n";
  } else if (std::strcmp(trait, "maxln") == 0) {
    std::cout << maxln << "\n";
  } else if (std::strcmp(trait, "minln") == 0) {
    std::cout << minln << "\n";
  } else if (std::strcmp(trait, "maxseq") == 0) {
    std::cout << sequences[max_index].size;
    long long i = 0;
    while (i < sequences[max_index].size) {
      std::cout << " " << sequences[max_index].data[i];
      ++i;
    }
    std::cout << "\n";
  } else if (std::strcmp(trait, "minseq") == 0) {
    std::cout << sequences[min_index].size;
    long long i = 0;
    while (i < sequences[min_index].size) {
      std::cout << " " << sequences[min_index].data[i];
      ++i;
    }
    std::cout << "\n";
  }

  return 0;
}

}
