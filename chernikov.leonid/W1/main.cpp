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
  while (true) {
    int count;
    if (!(std::cin >> count)) {
      if (std::cin.eof())
        break;
      std::cerr << "Failed to read number" << std::endl;
      return 2;
    }
    if (count < 0) {
      std::cerr << "Invalid sequence size" << std::endl;
      return 2;
    }

    input_empty = false;

    if (sequences_count >= sequences_capacity) {
      int new_capacity = sequences_capacity == 0 ? 4 : sequences_capacity * 2;
      Sequence *new_sequences = (Sequence *)realloc(sequences, new_capacity * sizeof(Sequence));
      if (!new_sequences) {
        std::cerr << "Memory allocation failed" << std::endl;
        return 1;
      }
      sequences = new_sequences;
      sequences_capacity = new_capacity;
    }
    Sequence *current_seq = &sequences[sequences_count];
    current_seq->size = count;
    current_seq->capacity = count;

    if (count > 0) {
      current_seq->elements = (int *)malloc(count * sizeof(int));
      if (!current_seq->elements) {
        std::cerr << "Memory allocation failed" << std::endl;
        return 1;
      }
    } else {
      current_seq->elements = nullptr;
    }

    for (int i = 0; i < count; i++) {
      int num;
      if (!(std::cin >> num)) {
        if (std::cin.eof()) {
          std::cerr << "Not enough elements" << std::endl;
          return 7;
        }
        std::cerr << "Failed to read number" << std::endl;
        return 2;
      }

      current_seq->elements[i] = num;

      if (all_elements_count >= all_elements_capacity) {
        int new_capacity = all_elements_capacity == 0 ? 16 : all_elements_capacity * 2;
        int *new_all_elements = (int *)realloc(all_elements, new_capacity * sizeof(int));
        if (!new_all_elements) {
          std::cerr << "Memory allocation failed" << std::endl;
          return 1;
        }
        all_elements = new_all_elements;
        all_elements_capacity = new_capacity;
      }

      all_elements[all_elements_count++] = num;
      has_elements = true;
    }

    if (count > max_seq_size) {
      max_seq_size = count;
    }

    sequences_count++;
  }
  if (input_empty) {
    std::cerr << "Empty input" << std::endl;
    return 6;
  }

  if (!has_elements) {
    std::cerr << "No elements" << std::endl;
    return 3;
  }

  if (trait == "size") {
    std::cout << all_elements_count << std::endl;
  } else if (trait == "median") {
    std::sort(all_elements, all_elements + all_elements_count);
    if (all_elements_count % 2 == 1) {
      std::cout << all_elements[all_elements_count / 2] << std::endl;
    } else {
      double median = (all_elements[all_elements_count / 2 - 1] + all_elements[all_elements_count / 2]) / 2.0;
      std::cout << std::fixed << std::setprecision(1) << median << std::endl;
    }
  } else if (trait == "maxIn") {
    std::cout << max_seq_size << std::endl;
  }

  for (int i = 0; i < sequences_count; i++) {
    free(sequences[i].elements);
  }
  free(sequences);
  free(all_elements);

  return 0;
}
