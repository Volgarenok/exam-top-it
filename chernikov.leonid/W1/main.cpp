#include <iostream>
#include <vector>
#include <forward_list>
#include <cstring>
int main(int argc, char **argv)
{
  if (argc != 2) {
    std::cerr << "Usage: " << argv[0] << " trait\n";
    return 4;
  }

  std::string trait = argv[1];
  const char *traits[] = {"lengths", "average", "minimums", "maximums", "sums"};
  bool valid = false;
  for (const char *t : traits) {
    if (strcmp(trait.c_str(), t) == 0) {
      valid = true;
      break;
    }
  }
  if (!valid) {
    std::cerr << "Invalid trait\n";
    return 5;
  }
  std::vector< std::vector< int > > sequences;
  bool hasElements = false;
  bool inputEmpty = true;
  while (true) {
    int count;
    if (!(std::cin >> count)) {
      if (std::cin.eof())
        break;
      std::cerr << "Failed to read number\n";
      return 2;
    }

    inputEmpty = false;

    std::vector< int > seq;
    try {
      seq.reserve(count);
    } catch (...) {
      std::cerr << "Memory allocation failed\n";
      return 1;
    }

    for (int i = 0; i < count; ++i) {
      int num;
      if (!(std::cin >> num)) {
        if (std::cin.eof()) {
          std::cerr << "Not enough elements\n";
          return 7;
        }
        std::cerr << "Failed to read number\n";
        return 2;
      }
      seq.push_back(num);
      hasElements = true;
    }

    sequences.push_back(seq);
  }
  if (inputEmpty) {
    std::cerr << "Empty input\n";
    return 6;
  }
  if (!hasElements) {
    std::cerr << "No elements\n";
    return 3;
  }
}
