#include <iostream>
#include <cstring>

namespace hvostov {
  void deleteArr(int ** arr, size_t & size);
  int * copyArr(int * arr, size_t len);
  void extendArr(int *** arr, size_t & size);
  void resizeArr(int *** arr, size_t & size, size_t new_size);
  void printArrays(int ** arrays, size_t size);
  size_t getSize(int ** arrays, size_t size);
  size_t getNegative(int ** arrays, size_t arrays_size);
  size_t getPositive(int ** arrays, size_t arrays_size);
}

size_t hvostov::getNegative(int ** arrays, size_t arrays_size)
{
  size_t answer = 0;
  for (size_t i = 0; i < arrays_size; i++) {
    for (size_t j = 1; j < arrays[i][0]; j++) {
      if (arrays[i][j] < 0) {
        answer++;
      }
    }
  }
  return answer;
}

size_t hvostov::getPositive(int ** arrays, size_t arrays_size)
{
  size_t answer = 0;
  for (size_t i = 0; i < arrays_size; i++) {
    for (size_t j = 1; j < arrays[i][0]; j++) {
      if (arrays[i][j] > 0) {
        answer++;
      }
    }
  }
  return answer;
}

size_t hvostov::getSize(int ** arrays, size_t size)
{
  size_t answer = 0;
  for (size_t i = 0; i < size; i++) {
    answer += arrays[i][0] - 1;
  }
  return answer;
}

void hvostov::deleteArr(int ** arr, size_t & size)
{
  for (size_t i = 0; i < size; i++) {
    delete[] arr[i];
  }
  delete[] arr;
  size = 0;
}

void hvostov::resizeArr(int *** arr, size_t & size, size_t new_size)
{
  int ** new_arr = new int*[new_size];
  size_t copy_size = size < new_size ? size : new_size;
  
  for (size_t i = 0; i < copy_size; i++) {
    int * copy = nullptr;
    try {
      copy = hvostov::copyArr((*arr)[i], (size_t)(*arr)[i][0]);
    } catch (const std::bad_alloc &) {
      for (size_t j = 0; j < i; j++) {
        delete[] new_arr[j];
      }
      delete[] new_arr;
      throw;
    }
    new_arr[i] = copy;
  }
  
  for (size_t i = copy_size; i < new_size; i++) {
    new_arr[i] = nullptr;
  }
  
  hvostov::deleteArr(*arr, size);
  size = new_size;
  *arr = new_arr;
}

int * hvostov::copyArr(int * arr, size_t len)
{
  int * copy = new int[len];
  for (size_t i = 0; i < len; i++) {
    copy[i] = arr[i];
  }
  return copy;
}

void hvostov::extendArr(int *** arr, size_t & size)
{
  size_t new_size = size == 0 ? 2 : size * 2;
  int ** new_arr = new int*[new_size];
  for (size_t i = 0; i < size; i++) {
    int * new_p = nullptr;
    try {
      new_p = hvostov::copyArr((*arr)[i], (size_t)(*arr)[i][0]);
    } catch (const std::bad_alloc & e) {
      for (size_t j = 0; j < i; j++) {
        delete[] new_arr[j];
      }
      delete[] new_arr;
      throw;
    }
    new_arr[i] = new_p;
  }
  for (size_t i = size; i < new_size; i++) {
    new_arr[i] = nullptr;
  }
  size_t old_size = size;
  hvostov::deleteArr(*arr, old_size);
  size = new_size;
  *arr = new_arr;
}

int main(int argc, char ** argv)
{
  if (argc > 2) {
    std::cerr << "Too many arguments!\n";
    return 4;
  } else if (argc < 2) {
    std::cerr << "Not enough arguments!\n";
    return 4;
  }
  char * trait = argv[1];
  bool correct_trait = strcmp(trait, "size") == 0;
  correct_trait = correct_trait || strcmp(trait, "median") == 0;
  correct_trait = correct_trait || strcmp(trait, "maxln") == 0;
  correct_trait = correct_trait || strcmp(trait, "maxseq") == 0;
  correct_trait = correct_trait || strcmp(trait, "negative") == 0;
  correct_trait = correct_trait || strcmp(trait, "positive") == 0;
  correct_trait = correct_trait || strcmp(trait, "medianln") == 0;
  correct_trait = correct_trait || strcmp(trait, "empty") == 0;
  correct_trait = correct_trait || strcmp(trait, "sum-negative") == 0;
  correct_trait = correct_trait || strcmp(trait, "sum-positive") == 0;
  correct_trait = correct_trait || strcmp(trait, "average") == 0;
  correct_trait = correct_trait || strcmp(trait, "sigma") == 0;
  correct_trait = correct_trait || strcmp(trait, "dobsov") == 0;
  correct_trait = correct_trait || strcmp(trait, "all") == 0;
  if (!correct_trait) {
    std::cerr << "Unknown trait\n";
    return 5;
  }
  size_t n = 2;
  int ** arrays = nullptr;
  size_t index = 0;
  size_t arrays_size = n;
  try {
    arrays = new int*[n];
    for (size_t i = 0; i < n; i++) {
      arrays[i] = nullptr;
    }
  } catch (const std::bad_alloc & e) {
    std::cerr << e.what() << "\n";
    return 1;
  }
  size_t iterations = 0;
  while (!std::cin.eof()) {
    size_t size = 0;
    std::cin >> size;
    if (size == 0) {
      continue;
    }
    if (!std::cin) {
      std::cerr << "Not correct size!\n";
      hvostov::deleteArr(arrays, arrays_size);
      return 2;
    }
    size++;
    int * arr = nullptr;
    try {
      arr = new int[size];
    } catch (const std::bad_alloc & e) {
      std::cerr << e.what() << "\n";
      hvostov::deleteArr(arrays, arrays_size);
      return 1;
    }
    arr[0] = size;
    for (size_t i = 1; i < size; i++) {
      std::cin >> arr[i];
      if (std::cin.eof() && i != size - 1) {
        std::cerr << "Not enough elements\n";
        return 7;
      }
    }
    
    if (!std::cin) {
      std::cerr << "Not correct number!\n";
      delete[] arr;
      hvostov::deleteArr(arrays, arrays_size);
      return 2;
    }
    
    arrays[index++] = arr;
    
    if (index == arrays_size) {
      try {
        hvostov::extendArr(&arrays, arrays_size);
      } catch (const std::bad_alloc & e) {
        hvostov::deleteArr(arrays, arrays_size);
        std::cerr << e.what() << "\n";
        return 1;
      }
    }
    iterations++;
  }
  if (iterations == 0) {
    std::cerr << "No input\n";
    return 6;
  }
  if (index > 0) {
    try {
      hvostov::resizeArr(&arrays, arrays_size, index);
    } catch (const std::bad_alloc & e) {
      hvostov::deleteArr(arrays, arrays_size);
      std::cerr << e.what() << "\n";
      return 1;
    }
  }
  arrays_size = index;
  if (arrays_size == 0) {
    std::cerr << "Empty input\n";
    return 3;
  }
  if (strcmp(trait, "size") == 0) {
    std::cout << hvostov::getSize(arrays, arrays_size) << "\n";
  } else if (strcmp(trait, "positive") == 0) {
    std::cout << hvostov::getPositive(arrays, arrays_size) << "\n";
  } else if (strcmp(trait, "negative") == 0) {
    std::cout << hvostov::getNegative(arrays, arrays_size) << "\n";
  } else {
    std::cout << "NOT SUPPORT\n";
  }
  hvostov::deleteArr(arrays, arrays_size);
  
  return 0;
}
