#include <iostream>

namespace kuznetsov {
  void append(int*** array, int** element, size_t capacity);
  void deleting(int** array, size_t count);
}

int main(int argc, char* args[])
{
  int** sequences = nullptr;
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
    for (; i < len; i++) {
      std::cin >> array[i];
    }
    if (i == len) {
      try {
        kuznetsov::append(&sequences, &array, count);
        count++;
      } catch (const std::bad_alloc&) {
        delete[] array;

      }
      continue;
    }
    if (std::cin.fail() && !std::cin.eof()) {
      delete[] array;
      return 2;
    } else if (i < len) {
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

