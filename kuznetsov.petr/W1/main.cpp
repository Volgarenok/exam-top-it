#include <iostream>

namespace kuznetsov {
  void append(int*** array, int** element, size_t capacity);
  void append(size_t** array, size_t element, size_t capacity);
  void deleting(int** array, size_t count);
  int match(const char* const* commands, const char* enter, size_t count);

  void size(int*** seqs, size_t** lens, size_t count);
  void median(int*** seqs, size_t** lens, size_t count);
  void maxln(int*** seqs, size_t** lens, size_t count);
  void maxseq(int*** seqs, size_t** lens, size_t count);
  void minln(int*** seqs, size_t** lens, size_t count);
  void minseq(int*** seqs, size_t** lens, size_t count);
  void negative(int*** seqs, size_t** lens, size_t count);
  void positive(int*** seqs, size_t** lens, size_t count);
  void medianln(int*** seqs, size_t** lens, size_t count);
  void empty(int*** seqs, size_t** lens, size_t count);
  void sumNegative(int*** seqs, size_t** lens, size_t count);
  void sumPositive(int*** seqs, size_t** lens, size_t count);
  void average(int*** seqs, size_t** lens, size_t count);
  void sigma(int*** seqs, size_t** lens, size_t count);
  void dobsov(int*** seqs, size_t** lens, size_t count);
  void all(int*** seqs, size_t** lens, size_t count);

}

int main(int argc, char* args[])
{
  using processArrayFunc = void(*)(int***, size_t**, size_t);
  size_t countCommands = 16;
  char* parametrs[] = {
    "size", "median", "maxln", "maxseq", "minln", "minseq", "negative", "positive", "medianln",
    "empty", "sum-negative", "sum-positive", "average", "sigma", "dobsov", "all"
  };

  int matched = kuznetsov::match(parametrs, args[1], countCommands);
  if (argc != 2 ||  matched == -1) {
    return 4;
  }

  int** sequences = nullptr;
  size_t* lensOfSeq = nullptr;
  size_t count = 0;
  do {
    size_t len = 0;
    std::cin >> len;
    if (std::cin.fail()) {
      return 2;
    }
    int* array = nullptr;
    try {
      array = new int[len];
    } catch (const std::bad_alloc&) {
      return 1;
    }
    size_t i = 0;
    for (; i < len && !std::cin.eof(); i++) {
      std::cin >> array[i];
    }
    if (i == len) {
      try {
        kuznetsov::append(&sequences, &array, count);
        kuznetsov::append(&lensOfSeq, len, count);
        count++;
      } catch (const std::bad_alloc&) {
        delete[] array;
        kuznetsov::deleting(sequences, count);
        delete[] lensOfSeq;
      }
      continue;
    }
    if (std::cin.fail() && !std::cin.eof()) {
      delete[] array;
      return 2;
    }
    if (i < len) {
      delete[] array;
      return 7;
    }

  } while (!std::cin.eof());



}

void kuznetsov::append(int*** array, int** element, size_t capacity)
{
  int** newSeq = new int*[capacity + 1];
  for (size_t i = 0; i < capacity; ++i) {
    newSeq[i] = (*array)[i];
  }
  newSeq[capacity] = *element;
  delete[] *array;
  *array = newSeq;
}

void kuznetsov::deleting(int** array, size_t count)
{
  for (size_t i = 0; i < count; ++i) {
    delete[] array[i];
  }
  delete[] array;
}

int kuznetsov::match(const char* const* commands, const char* enter, size_t count)
{
  for (int i = 0; i < count; ++i) {
    if (std::strcmp(commands[i], enter) == 0) {
      return i;
    }
  }
  return -1;
}

void kuznetsov::append(size_t** array, size_t element, size_t capacity)
{
  size_t* newArr = new size_t[capacity + 1];
  for (size_t i = 0; i < capacity; ++i) {
    newArr[i] = (*array)[i];
  }
  newArr[capacity] = element;
  delete[] *array;
  *array = newArr;
}
