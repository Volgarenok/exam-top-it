#include <iostream>

namespace permyakov
{
  int ** inArrs(std::istream & in, size_t & size);
  int * inArr(std::istream & in, const size_t size);
  int ** addArr(int ** arrs, size_t & size, int * arr);
  void rmArrs(int ** arrs, const size_t size);
}

int main(int argc, char ** argv)
{
  namespace per = permyakov;
  if (argc != 1) {
    return 4;
  }
  char * treat = argv[0];
  std::cout << treat;
  size_t size = 0;
  int ** arrs = nullptr;
  try {
    arrs = per::inArrs(std::cin, size);
  } catch (std::bad_alloc()){
    return 1;
  } catch (...) {
    return 2;
  }
  delete[] arrs;
  return 0;
}

void permyakov::inArrs(std::istream & in, int ** arr, size_t & size)
{
  int s = 0;
  int * tarr = nullptr;
  for(size_t i = 0; !std::cin.fail(); ++i){
    in >> s;
    try {
      tarr = inArr(in, s);
    } catch (...) {
      rmArrs(arr, size);
      throw;
    }
    try {
      arr = addArr(arr, size, tarr);
    } catch (...) {
      delete tarr;
      rmArrs(arr, size);
      throw;
    }
  }
  return;
}

int * permyakov::inArr(std::istream & in, const size_t size)
{
  return 0;
}

int ** permyakov::addArr(int ** arrs, size_t & size, int * arr)
{
  int ** narrs = new narrs * (size + 1);
  for(size_t i = 0; i < size; ++i) {
    narrs[i] = arrs[i];
  }
  narrs[size] = arr;
  size++;
  delete[] arrs;
  return narrs;
}

void rmArrs (int ** arrs, const size_t size)
{
  for(size_t i = 0; i < size; ++i) {
    delete arr[i];
  }
  delete[] arr;
}

