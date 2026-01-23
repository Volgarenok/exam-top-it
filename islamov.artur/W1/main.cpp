#include <iostream>
#include <vector>
#include <string>
#include <limits>

int main(int argc, char* argv[]) {
  if (argc != 2) {
    std::cerr << "Error: need exactly one argument" << std::endl;
    return 4;
  }
  std::string arg = argv[1];
  if (arg != "size" && arg != "maxln" && arg != "minln" && arg != "negative" && arg != "positive") {
    std::cerr << "<NOT SUPPORTED>" << std::endl;
    return 5;
  }
  std::vector< std::vector< long > > seqs;
  long total = 0;
  long max_len = 0;
  long min_len = std::numeric_limits< long >::max();
  long neg_count = 0;
  long pos_count = 0;
  bool has_input = false;
  while (true) {
    long n = 0;
    if (not (std::cin >> n)) {
      if (std::cin.eof() && !has_input) {
        std::cerr << "Error: empty input" << std::endl;
        return 6;
      }
      if (std::cin.eof()) {
        break;
      }
      std::cerr << "Error: failed to parse number" << std::endl;
      return 2;
    }
    has_input = true;
    if (n < 0) {
      std::cerr << "Error: failed to parse number" << std::endl;
      return 2;
    }
    if (n > max_len) {
      max_len = n;
    }
    if (n < min_len) {
      min_len = n;
    }
    std::vector<long> seq;
    try {
      seq.reserve(n);
    } catch (...) {
      std::cerr << "Error: memory allocation failed" << std::endl;
      return 1;
    }
    for (long i = 0; i < n; ++i) {
      long val = 0;
      if (not (std::cin >> val)) {
        if (std::cin.eof()) {
          std::cerr << "Error: insufficient elements in sequence" << std::endl;
          return 7;
        }
        std::cerr << "Error: failed to parse number" << std::endl;
        return 2;
      }
      try {
        seq.push_back(val);
        if (val < 0) {
          ++neg_count;
        } else if (val > 0) {
          ++pos_count;
        }
      } catch (...) {
        std::cerr << "Error: memory allocation failed" << std::endl;
        return 1;
      }
    }
    total += n;
    try {
      seqs.push_back(seq);
    } catch (...) {
      std::cerr << "Error: memory allocation failed" << std::endl;
      return 1;
    }
    if (std::cin.eof()) {
      break;
    }
  }
  if (total == 0) {
    std::cerr << "Error: no elements found" << std::endl;
    return 3;
  }
  if (min_len == std::numeric_limits< long >::max()) {
    min_len = 0;
  }
  if (arg == "size") {
    std::cout << total << std::endl;
  } else if (arg == "maxln") {
    std::cout << max_len << std::endl;
  } else if (arg == "minln") {
    std::cout << min_len << std::endl;
  } else if (arg == "negative") {
    std::cout << neg_count << std::endl;
  } else if (arg == "positive") {
    std::cout << pos_count << std::endl;
  }
  return 0;
}
