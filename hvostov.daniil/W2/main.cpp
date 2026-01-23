#include <iostream>
#include <cstring>
#include <fstream>

namespace hvostov {
  void deleteArr(int ** arr, size_t & size, size_t * sizes = nullptr);
  int * copyArr(int * arr, size_t len);
  void extendArr(int *** arr, size_t & size, size_t ** sizes = nullptr);
  void resizeArr(int *** arr, size_t & size, size_t new_size, size_t ** sizes = nullptr);
  void printArrays(int ** arrays, size_t size, size_t * sizes = nullptr);
  size_t getSize(int ** arrays, size_t size, size_t * sizes = nullptr);
  size_t getNegative(int ** arrays, size_t arrays_size, size_t * sizes = nullptr);
  size_t getPositive(int ** arrays, size_t arrays_size, size_t * sizes = nullptr);
}

size_t hvostov::getNegative(int ** arrays, size_t arrays_size, size_t * sizes)
{
  size_t answer = 0;
  for (size_t i = 0; i < arrays_size; i++) {
    for (size_t j = 0; j < (sizes ? sizes[i] : static_cast<size_t>(arrays[i][0])); j++) {
      if (arrays[i][j] < 0) {
        answer++;
      }
    }
  }
  return answer;
}

size_t hvostov::getPositive(int ** arrays, size_t arrays_size, size_t * sizes)
{
  size_t answer = 0;
  for (size_t i = 0; i < arrays_size; i++) {
    for (size_t j = 0; j < (sizes ? sizes[i] : static_cast<size_t>(arrays[i][0])); j++) {
      if (arrays[i][j] > 0) {
        answer++;
      }
    }
  }
  return answer;
}

size_t hvostov::getSize(int ** arrays, size_t size, size_t * sizes)
{
  size_t answer = 0;
  for (size_t i = 0; i < size; i++) {
    answer += (sizes ? sizes[i] : static_cast<size_t>(arrays[i][0]));
  }
  return answer;
}

void hvostov::deleteArr(int ** arr, size_t & size, size_t * sizes)
{
  for (size_t i = 0; i < size; i++) {
    delete[] arr[i];
  }
  delete[] arr;
  if (sizes) {
    delete[] sizes;
  }
  size = 0;
}

void hvostov::resizeArr(int *** arr, size_t & size, size_t new_size, size_t ** sizes)
{
  int ** new_arr = new int*[new_size];
  size_t * new_sizes = nullptr;
  if (sizes && *sizes) {
    new_sizes = new size_t[new_size];
  }
  size_t copy_size = size < new_size ? size : new_size;
  for (size_t i = 0; i < copy_size; i++) {
    size_t len = (sizes && *sizes) ? (*sizes)[i] : static_cast<size_t>((*arr)[i][0]);
    int * copy = nullptr;
    try {
      copy = hvostov::copyArr((*arr)[i], len);
    } catch (const std::bad_alloc &) {
      for (size_t j = 0; j < i; j++) {
        delete[] new_arr[j];
      }
      delete[] new_arr;
      if (new_sizes) delete[] new_sizes;
      throw;
    }
    new_arr[i] = copy;
    if (new_sizes) {
      new_sizes[i] = len;
    }
  }
  for (size_t i = copy_size; i < new_size; i++) {
    new_arr[i] = nullptr;
    if (new_sizes) {
      new_sizes[i] = 0;
    }
  }
  hvostov::deleteArr(*arr, size, (sizes && *sizes) ? *sizes : nullptr);
  size = new_size;
  *arr = new_arr;
  if (sizes && *sizes) {
    *sizes = new_sizes;
  }
}

int * hvostov::copyArr(int * arr, size_t len)
{
  int * copy = new int[len];
  for (size_t i = 0; i < len; i++) {
    copy[i] = arr[i];
  }
  return copy;
}

void hvostov::extendArr(int *** arr, size_t & size, size_t ** sizes)
{
  size_t new_size = size == 0 ? 2 : size * 2;
  int ** new_arr = new int*[new_size];
  size_t * new_sizes = nullptr;
  if (sizes && *sizes) {
    new_sizes = new size_t[new_size];
  }
  for (size_t i = 0; i < size; i++) {
    size_t len = (sizes && *sizes) ? (*sizes)[i] : static_cast<size_t>((*arr)[i][0]);
    int * new_p = nullptr;
    try {
      new_p = hvostov::copyArr((*arr)[i], len);
    } catch (const std::bad_alloc & e) {
      for (size_t j = 0; j < i; j++) {
        delete[] new_arr[j];
      }
      delete[] new_arr;
      if (new_sizes) delete[] new_sizes;
      throw;
    }
    new_arr[i] = new_p;
    if (new_sizes) {
      new_sizes[i] = len;
    }
  }
  for (size_t i = size; i < new_size; i++) {
    new_arr[i] = nullptr;
    if (new_sizes) {
      new_sizes[i] = 0;
    }
  }
  size_t old_size = size;
  hvostov::deleteArr(*arr, old_size, (sizes && *sizes) ? *sizes : nullptr);
  size = new_size;
  *arr = new_arr;
  if (sizes && *sizes) {
    *sizes = new_sizes;
  }
}

void processInputFiles(int start_idx, int argc, char** argv, 
                      int**& arrays, size_t& arrays_size, size_t*& sizes, 
                      size_t& index, size_t& iterations, std::ofstream& output_file) {
  for (int file_idx = start_idx; file_idx < argc; file_idx++) {
    std::ifstream input_file(argv[file_idx]);
    if (!input_file.is_open()) {
      std::cerr << "Cannot open input file: " << argv[file_idx] << "\n";
      hvostov::deleteArr(arrays, arrays_size, sizes);
      exit(8);
    }
    
    while (!input_file.eof()) {
      size_t size = 0;
      input_file >> size;
      if (input_file.eof()) {
        break;
      }
      if (size == 0) {
        continue;
      }
      if (!input_file) {
        std::cerr << "Not correct size in file " << argv[file_idx] << "!\n";
        hvostov::deleteArr(arrays, arrays_size, sizes);
        exit(2);
      }
      
      int * arr = nullptr;
      try {
        arr = new int[size];
      } catch (const std::bad_alloc & e) {
        std::cerr << e.what() << "\n";
        hvostov::deleteArr(arrays, arrays_size, sizes);
        exit(1);
      }
      
      sizes[index] = size;
      
      for (size_t i = 0; i < size; i++) {
        input_file >> arr[i];
        if (input_file.eof() && i != size - 1) {
          delete[] arr;
          hvostov::deleteArr(arrays, arrays_size, sizes);
          std::cerr << "Not enough elements in file " << argv[file_idx] << "\n";
          exit(7);
        }
        if (!input_file) {
          std::cerr << "Not correct number in file " << argv[file_idx] << "!\n";
          delete[] arr;
          hvostov::deleteArr(arrays, arrays_size, sizes);
          exit(2);
        }
      }
      
      arrays[index++] = arr;
      
      if (index == arrays_size) {
        try {
          hvostov::extendArr(&arrays, arrays_size, &sizes);
        } catch (const std::bad_alloc & e) {
          hvostov::deleteArr(arrays, arrays_size, sizes);
          std::cerr << e.what() << "\n";
          exit(1);
        }
      }
      iterations++;
      
      for (size_t i = 0; i < size; i++) {
        output_file << arr[i];
        if (i < size - 1) output_file << " ";
      }
      output_file << "\n";
    }
    
    input_file.close();
  }
}

int main(int argc, char ** argv)
{
  if (argc < 3) {
    std::cerr << "Not enough arguments! Minimum 3 arguments required.\n";
    return 4;
  }
  
  char * trait = argv[1];
  char * output_filename = argv[2];
  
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
  
  std::ofstream output_file(output_filename);
  if (!output_file.is_open()) {
    std::cerr << "Cannot open output file: " << output_filename << "\n";
    return 8;
  }
  
  size_t n = 20;
  int ** arrays = nullptr;
  size_t index = 0;
  size_t arrays_size = n;
  size_t * sizes = nullptr;
  size_t iterations = 0;
  
  try {
    arrays = new int*[n];
    sizes = new size_t[n];
    for (size_t i = 0; i < n; i++) {
      arrays[i] = nullptr;
      sizes[i] = 0;
    }
  } catch (const std::bad_alloc & e) {
    std::cerr << e.what() << "\n";
    if (sizes) delete[] sizes;
    output_file.close();
    return 1;
  }
  
  if (argc == 3) {
    std::cerr << "No input files specified\n";
    hvostov::deleteArr(arrays, arrays_size, sizes);
    output_file.close();
    return 4;
  }
  
  processInputFiles(3, argc, argv, arrays, arrays_size, sizes, index, iterations, output_file);
  
  if (iterations == 0) {
    hvostov::deleteArr(arrays, arrays_size, sizes);
    output_file.close();
    std::cerr << "No input\n";
    return 6;
  }
  
  if (index > 0) {
    try {
      hvostov::resizeArr(&arrays, arrays_size, index, &sizes);
    } catch (const std::bad_alloc & e) {
      hvostov::deleteArr(arrays, arrays_size, sizes);
      output_file.close();
      std::cerr << e.what() << "\n";
      return 1;
    }
  }
  
  arrays_size = index;
  
  if (arrays_size == 0) {
    hvostov::deleteArr(arrays, arrays_size, sizes);
    output_file.close();
    std::cerr << "Empty input\n";
    return 3;
  }
  
  if (strcmp(trait, "size") == 0) {
    std::cout << hvostov::getSize(arrays, arrays_size, sizes) << "\n";
  } else if (strcmp(trait, "positive") == 0) {
    std::cout << hvostov::getPositive(arrays, arrays_size, sizes) << "\n";
  } else if (strcmp(trait, "negative") == 0) {
    std::cout << hvostov::getNegative(arrays, arrays_size, sizes) << "\n";
  } else {
    std::cout << "NOT SUPPORT\n";
  }
  
  hvostov::deleteArr(arrays, arrays_size, sizes);
  output_file.close();
  return 0;
}
