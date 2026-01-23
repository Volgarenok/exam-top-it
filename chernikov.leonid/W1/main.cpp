#include <iostream>
#include <cstring>
#include <cstdlib>
#include <iomanip>
#include <algorithm>

struct Sequence
{
  int *elements;
  int size;
  int capacity;
};

int main(int argc, char *argv[])
{
  if (argc != 2) {
    std::cerr << "Usage: " << argv[0] << " trait" << std::endl;
    return 4;
  }

  std::string trait = argv[1];
  const char *traits[] = {"size", "median", "maxIn"};
  bool valid = false;
  for (const char *t : traits) {
    if (strcmp(trait.c_str(), t) == 0) {
      valid = true;
      break;
    }
  }
  if (!valid) {
    std::cout << "<NOT SUPPORT>" << std::endl;
    return 0;
  }
  Sequence *sequences = nullptr;
  int sequences_count = 0;
  int sequences_capacity = 0;

  int *all_elements = nullptr;
  int all_elements_count = 0;
  int all_elements_capacity = 0;

  bool has_elements = false;
  bool input_empty = true;
  int max_seq_size = 0;
  return 0;
}
