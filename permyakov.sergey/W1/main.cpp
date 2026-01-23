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

int ** permyakov::inArrs(std::istream & in, size_t & size)
{
  int ** arr = new int * [size];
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
  return arr;
}

int * permyakov::inArr(std::istream & in, const size_t size)
{
  int * arr = new int[size + 1];
  arr[0] = int(size);
  for(size_t i = 1; i < size + 1; ++i) {
    in >> arr[i];
    if(in.fail()) {
      delete arr;
      throw std::logic_error("err7");
    }
  }
  return arr;
}

int ** permyakov::addArr(int ** arrs, size_t & size, int * arr)
{
  int ** narrs = new int * [size + 1];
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
    delete arrs[i];
  }
  delete[] arrs;
}

