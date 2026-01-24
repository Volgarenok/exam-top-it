#include <iostream>
#include <cstring>
#include <cmath>
#include <new>

namespace shigarev {

struct Sequence {
  long long* data;
  long long size;
};

void swapValues(long long& left,
                long long& right)
{
  const long long temp = left;
  left = right;
  right = temp;
}

void sortArray(long long* array,
               const long long size)
{
  long long i = 0;
  while (i < size) {
    long long j = i + 1;
    while (j < size) {
      if (array[j] < array[i]) {
        swapValues(array[i],
                   array[j]);
      }
      ++j;
    }
    ++i;
  }
}

int main(int argc,
         char** argv)
{
  if (argc != 2) {
    return 4;
  }

  const char* const trait = argv[1];

  const bool is_all =
    std::strcmp(trait,
                "all") == 0;

  const bool supported =
    is_all ||
    std::strcmp(trait,
                "size") == 0 ||
    std::strcmp(trait,
                "median") == 0 ||
    std::strcmp(trait,
                "maxln") == 0 ||
    std::strcmp(trait,
                "maxseq") == 0 ||
    std::strcmp(trait,
                "minln") == 0 ||
    std::strcmp(trait,
                "minseq") == 0 ||
    std::strcmp(trait,
                "negative") == 0 ||
    std::strcmp(trait,
                "positive") == 0 ||
    std::strcmp(trait,
                "medianln") == 0 ||
    std::strcmp(trait,
                "empty") == 0 ||
    std::strcmp(trait,
                "sum-negative") == 0 ||
    std::strcmp(trait,
                "sum-positive") == 0 ||
    std::strcmp(trait,
                "average") == 0 ||
    std::strcmp(trait,
                "sigma") == 0 ||
    std::strcmp(trait,
                "dobsov") == 0;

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
  long long positive_count = 0;
  long long negative_count = 0;
  long long sum_positive = 0;
  long long sum_negative = 0;
  long long empty_count = 0;
  long long max_length = -1;
  long long min_length = -1;
  long long max_index = -1;
  long long min_index = -1;
  long long dobsov_count = 0;

  long long seq = 0;
  while (seq < sequence_count) {
    const Sequence& current = sequences[seq];

    if (current.size == 0) {
      ++empty_count;
    }

    if (max_length < 0 || current.size > max_length) {
      max_length = current.size;
      max_index = seq;
    }

    if (min_length < 0 || current.size < min_length) {
      min_length = current.size;
      min_index = seq;
    }

    long long sum = 0;
    long long i = 0;
    while (i < current.size) {
      const long long value = current.data[i];
      ++total_size;
      sum += value;

      if (value > 0) {
        ++positive_count;
        sum_positive += value;
      }

      if (value < 0) {
        ++negative_count;
        sum_negative += value;
      }

      ++i;
    }

    if (sum < 61) {
      ++dobsov_count;
    }

    ++seq;
  }

  if (is_all || std::strcmp(trait, "size") == 0) {
    std::cout << total_size << "\n";
  }

  if (is_all || std::strcmp(trait, "negative") == 0) {
    std::cout << negative_count << "\n";
  }

  if (is_all || std::strcmp(trait, "positive") == 0) {
    std::cout << positive_count << "\n";
  }

  if (is_all || std::strcmp(trait, "sum-negative") == 0) {
    std::cout << sum_negative << "\n";
  }

  if (is_all || std::strcmp(trait, "sum-positive") == 0) {
    std::cout << sum_positive << "\n";
  }

  if (is_all || std::strcmp(trait, "empty") == 0) {
    std::cout << empty_count << "\n";
  }

  if (is_all || std::strcmp(trait, "maxln") == 0) {
    std::cout << max_length << "\n";
  }

  if (is_all || std::strcmp(trait, "minln") == 0) {
    std::cout << min_length << "\n";
  }

  if (is_all || std::strcmp(trait, "maxseq") == 0) {
    std::cout << sequences[max_index].size;
    long long i = 0;
    while (i < sequences[max_index].size) {
      std::cout << " " << sequences[max_index].data[i];
      ++i;
    }
    std::cout << "\n";
  }

  if (is_all || std::strcmp(trait, "minseq") == 0) {
    std::cout << sequences[min_index].size;
    long long i = 0;
    while (i < sequences[min_index].size) {
      std::cout << " " << sequences[min_index].data[i];
      ++i;
    }
    std::cout << "\n";
  }

  if (is_all || std::strcmp(trait, "average") == 0) {
    const double average =
      static_cast<double>(sum_positive + sum_negative) /
      static_cast<double>(total_size);
    std::cout << average << "\n";
  }

  if (is_all || std::strcmp(trait, "median") == 0) {
    long long* all_values =
      new long long[total_size];

    long long index = 0;
    seq = 0;
    while (seq < sequence_count) {
      long long i = 0;
      while (i < sequences[seq].size) {
        all_values[index] =
          sequences[seq].data[i];
        ++index;
        ++i;
      }
      ++seq;
    }

    sortArray(all_values,
              total_size);

    if (total_size % 2 == 1) {
      std::cout <<
        all_values[total_size / 2] << "\n";
    } else {
      const double med =
        (static_cast<double>(all_values[total_size / 2 - 1]) +
         static_cast<double>(all_values[total_size / 2])) / 2.0;
      std::cout << med << "\n";
    }

    delete[] all_values;
  }

  if (is_all || std::strcmp(trait, "medianln") == 0) {
    long long* lengths =
      new long long[sequence_count];

    seq = 0;
    while (seq < sequence_count) {
      lengths[seq] = sequences[seq].size;
      ++seq;
    }

    sortArray(lengths,
              sequence_count);

    if (sequence_count % 2 == 1) {
      std::cout <<
        lengths[sequence_count / 2] << "\n";
    } else {
      const double med =
        (static_cast<double>(lengths[sequence_count / 2 - 1]) +
         static_cast<double>(lengths[sequence_count / 2])) / 2.0;
      std::cout << med << "\n";
    }

    delete[] lengths;
  }

  if (is_all || std::strcmp(trait, "sigma") == 0) {
    const double avg =
      static_cast<double>(sum_positive + sum_negative) /
      static_cast<double>(total_size);

    double variance_sum = 0.0;

    seq = 0;
    while (seq < sequence_count) {
      long long i = 0;
      while (i < sequences[seq].size) {
        const double diff =
          static_cast<double>(sequences[seq].data[i]) - avg;
        variance_sum += diff * diff;
        ++i;
      }
      ++seq;
    }

    const double sigma =
      std::sqrt(variance_sum /
                static_cast<double>(total_size));

    std::cout << sigma << "\n";
  }

  if (is_all || std::strcmp(trait, "dobsov") == 0) {
    std::cout << dobsov_count << "\n";
  }

  return 0;
}

}
