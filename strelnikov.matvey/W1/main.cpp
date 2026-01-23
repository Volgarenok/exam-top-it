#include <cstddef>
#include <iostream>
#include <new>

bool check_trait(char *trait);

int *input_array(size_t &count)
{
  int *arr = nullptr;
  size_t size = 0, cnt = 0;
  int val;
  while (std::cin >> val) {
    if (cnt == size) {
      size = size > 0 ? size * 2 : 1;
      int *newArr = nullptr;
      try {
        newArr = new int[size];
      } catch (const std::bad_alloc &e) {
        delete[] arr;
        throw;
      }
      for (size_t i = 0; i < cnt; ++i) {
        newArr[i] = arr[i];
      }
    }
    arr[cnt] = val;
    ++cnt;
  }
  count = cnt;
  return arr;
}

int main(int argc, char **argv)
{
  if (argc != 2) {
    return 4;
  }
  if (!check_trait(argv[1])) {
    std::cout << "Not support\n";
    return 5;
  }
  size_t count = 0;
  int *arr = nullptr;
  try {
    arr = input_array(count);
  } catch (const std::bad_alloc &e) {
    return 1;
  }
}
