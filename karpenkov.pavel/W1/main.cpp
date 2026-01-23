#include <iostream>

int main(int argc, char **argv)
{
  if (argc != 2) {
    std::cerr << "Ошибка: требуется ровно один аргумент" << std::endl;
    return 4;
  }
  std::string trait = argv[1];
  bool is_supported = false;
  if (trait == "size" || trait == "negative" || trait == "positive" ||
       trait == "average" || trait == "maxln" || trait == "minln" || trait == "all") {
    is_supported = true;
  }
  if (!is_supported) {
    std::cout << "<NOT SUPPORT>" << std::endl;
    return 5;
  }

  size_t ** sequences = nullptr;
  size_t * sizes = nullptr;
  size_t seq_count =0;
  size_t capacity = 10;

  try {
    sequences = new size_t*[capacity];
    sizes = new size_t[capacity];
  } catch (std::bad_alloc&) {
    std::cerr << "Ошибка выделения памяти" << std::endl;
    return 1;
  }

  size_t total_elements = 0;

  while (true) {
    size_t count;
    if (!(std::cin >> count)) {
      if (std::cin.eof()) {
        std::cerr << "Ввод пуст" << std::endl;
        break;
      }
      for (size_t i = 0; i < seq_count; i++){
        delete[] sequences[i];
      }
      delete[] sequences;
      delete[] sizes;
      return 2;
    }
    try{
      size_t * seq = new size_t [count];
    } catch (std::bad_alloc&) {
      for (size_t i = 0; i < seq_count; i++) {
        delete[] sequences[i];
      }
      delete[] sequences;
      delete[] sizes;

      std::cerr << "Ошибка выделения памяти" << std::endl;
      return 1;
    }
    for (size_t i = 0; i < count; i++) {
      if (!(std::cin >> seq[i])) {
        delete[] seq;
        for (size_t j = 0; j < seq_count; j++) delete[] sequences[j];
        delete[] sequences;
        delete[] sizes;
        return 7;
      }
      total_elements++;
    }
    sequences[seq_count] = seq;
    sizes[seq_count] = count;
    seq_count++;
  }
  if (trait == "size") {
    std::cout << total_elements << std::endl;
  } else if (trait == "negative") {
    int count = 0;
    for (size_t i = 0; i < seq_count; i++) {
      for (size_t j = 0; j < sizes[i]; j++) {
        if (sequences[i][j] < 0) count++;
      }
    }
    std::cout << count << std::endl;
  } else if (trait == "average") {
    double sum = 0;
    for (size_t i = 0; i < seq_count; i++) {
      for (size_t j = 0; j < sizes[i]; j++) {
        sum += sequences[i][j];
      }
    }
    std::cout << (sum / total_elements) << std::endl;
  } else if (trait == "maxln") {
    size_t max_len = 0;
    for (size_t i = 0; i < seq_count; i++) {
      if (sizes[i] > max_len) max_len = sizes[i];
    }
    std::cout << max_len << std::endl;
  }

  else if (trait == "minln") {
    size_t min_len = 1000000;
    for (size_t i = 0; i < seq_count; i++) {
      if (sizes[i] < min_len && sizes[i] > 0) min_len = sizes[i];
    }
    if (min_len == 1000000) min_len = 0;
    std::cout << min_len << std::endl;
  }

  return 0;
}
