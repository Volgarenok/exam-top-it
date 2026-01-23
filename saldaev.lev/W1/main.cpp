#include <iostream>

namespace saldaev
{
  const size_t Step = 10;

}

int main(int argc, char **argv)
{
  if (argc != 2) {
    std::cerr << "wrong amount of arguments\n";
    return 4;
  }
  size_t mode = 0;

  std::string mode_name = argv[1];
  if (mode_name == "size") {
    mode = 1;
  } else if (mode_name == "median") {
    mode = 2;
  } else if (mode_name == "maxln") {
    mode = 3;
  } else if (mode_name == "maxseq") {
    mode = 4;
  } else if (mode_name == "negative") {
    mode = 5;
  } else if (mode_name == "positive") {
    mode = 6;
  } else if (mode_name == "medianln") {
    mode = 7;
  } else if (mode_name == "empty") {
    mode = 8;
  } else if (mode_name == "sum-negative") {
    mode = 9;
  } else if (mode_name == "sum-positive") {
    mode = 10;
  } else if (mode_name == "average") {
    mode = 11;
  } else if (mode_name == "sigma") {
    mode = 12;
  } else if (mode_name == "dobsov") {
    mode = 13;
  } else if (mode_name == "all") {
    mode = 14;
  } else {
    std::cerr << "wrong argument\n";
    return 4;
  }

  if (mode > 1) {
    std::cout << "<NOT SUPPORT>\n";
    return 0;
  }

  long long **subsequences = nullptr;
  size_t *lengths = nullptr;
  try {
    subsequences = new long long *[saldaev::Step];
    lengths = new size_t[saldaev::Step];
  } catch (...) {
    std::cerr << "memory error\n";
    return 1;
  }
  size_t capacity = saldaev::Step;
  size_t size = 0;

  size_t length = 0;
  long long reand = 0;
  size_t iteration_count = 0;
  while (std::cin >> length) {
    iteration_count++;
    if (length == 0) {
      continue;
    }

    if (size == capacity) {
      long long **tmp_s = nullptr;
      size_t *tmp_l = nullptr;
      try {
        tmp_l = new size_t[saldaev::Step];
        tmp_s = new long long *[capacity + saldaev::Step];
      } catch (...) {
        std::cerr << "memory error\n";
        return 1;
      }

      for (size_t i = 0; i < size; i++) {
        tmp_s[i] = subsequences[i];
        tmp_l[i] = lengths[i];
      }
      capacity += saldaev::Step;
      delete[] subsequences;
      delete[] lengths;
      subsequences = tmp_s;
      lengths = tmp_l;
    }

    long long *t = nullptr;
    try {
      t = new long long[length];
    } catch (...) {
      std::cerr << "memory error\n";
      return 1;
    }

    for (size_t i = 0; i < length; i++) {
      std::cin >> reand;
      t[i] = reand;
    }
    if (std::cin.fail()) {
      if (std::cin.eof()) {
        std::cerr << "interrupted subsequence\n";
        return 7;
      }
      std::cerr << "bad simbol\n";
      return 2;
    }

    subsequences[size] = t;
    lengths[size] = length;
    size++;
  }

  if (std::cin.eof()) {
    if (iteration_count == 0) {
      std::cerr << "empty input\n";
      return 6;
    }
    if (size == 0) {
      std::cerr << "all empty\n";
      return 3;
    }

    if (mode == 1) {
      size_t res = 0;
      for (size_t i = 0; i < size; i++) {
        res += lengths[i];
      }
      std::cout << res;
      return 0;
    }
  }
  std::cerr << "bad simbol\n";
  return 2;
}
