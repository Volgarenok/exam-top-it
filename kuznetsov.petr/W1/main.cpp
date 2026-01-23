#include <iostream>

namespace kuznetsov {

}

int main(int argc, char* args[])
{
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




}