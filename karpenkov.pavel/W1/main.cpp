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

  int ** sequences = nullptr;
  int * sizes = nullptr;
  int seq_count =0;
  int capacity = 10;

  try {
    sequences = new int*[capacity];
    sizes = new int[capacity];
  } catch (std::bad_alloc&) {
    std::cerr << "Ошибка выделения памяти" << std::endl;
    return 1;
  }

  int total_elements = 0;

  while (true) {
    int count;
    if (!(std::cin >> count)) {
      if (std::cin.eof()) {
        std::cerr << "Ввод пуст" << std::endl;
        break;
      }
      for (int i = 0; i < seq_count; i++){
        delete[] sequences[i];
      }
      delete[] sequences;
      delete[] sizes;
      return 2;
    }
    if (count < 0) {
      for (int i = 0; i < seq_count; i++) {
        delete[] sequences[i];
      }
      delete[] sequences;
      delete[] sizes;
      std::cerr << "Ошибка: отрицательный размер последовательности" << std::endl;
      return 2;
    }
    int * seq = nullptr;

    if (count > 0){
      try{
        seq = new int [count];
    } catch (std::bad_alloc&) {
      for (int i = 0; i < seq_count; i++) {
        delete[] sequences[i];
      }
      delete[] sequences;
      delete[] sizes;

      std::cerr << "Ошибка выделения памяти" << std::endl;
      return 1;
    }
    }
    for (int i = 0; i < count; i++) {
      int value;
      if (!(std::cin >> value)) {
        delete[] seq;
        for (int j = 0; j < seq_count; j++) delete[] sequences[j];
        delete[] sequences;
        delete[] sizes;
        return 7;
      }
      if (seq != nullptr){
        seq[i] = value;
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
    int count_neg = 0;
    for (int i = 0; i < seq_count; i++) {
      for (int j = 0; j < sizes[i]; j++) {
        if (sequences[i][j] < 0) count_neg++;
      }
    }
    std::cout << count_neg << std::endl;
  } else if (trait == "average") {
    double sum = 0;
    for (int i = 0; i < seq_count; i++) {
      for (int j = 0; j < sizes[i]; j++) {
        sum += sequences[i][j];
      }
    }
    std::cout << (sum / total_elements) << std::endl;
  } else if (trait == "maxln") {
    int max_len = 0;
    for (int i = 0; i < seq_count; i++) {
      if (sizes[i] > max_len) max_len = sizes[i];
    }
    std::cout << max_len << std::endl;
  } else if (trait == "minln") {
    int min_len = 1000000;
    for (int i = 0; i < seq_count; i++) {
      if (sizes[i] < min_len && sizes[i] > 0) min_len = sizes[i];
    }
    if (min_len == 1000000) min_len = 0;
    std::cout << min_len << std::endl;
  } else if (trait == "positive") {
    int count_pos = 0;
    for (int i = 0; i < seq_count; i++) {
      for (int j = 0; j < sizes[i]; j++) {
        if (sequences[i][j] > 0) count_pos++;
      }
    }
    std::cout << count_pos << std::endl;
  }
  return 0;
}
