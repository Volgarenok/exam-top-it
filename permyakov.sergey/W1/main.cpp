#include <iostream>

namespace permyakov
{
  int ** inArrs(std::istream & in, size_t & size);
  int * inArr(std::istream & in, const size_t size);
  int ** addArr(int ** arrs, int * arr);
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
    arrs = per::inArrs(std::cin, arrs, size);
  } catch (std::bad_alloc()){
    return 1;
  } catch (...) {
    return 2;
  }
  delete[] arrs;
  return 0;
}

void permyakov::inArrs(std::istream & in, int * arr, size_t & size)
{
  int s = 0;
  for(size_t i = 0; !std::cin.fail(); ++i){
    cin >> s;
    try {
      arr[i] = inArr(in, s);
    } catch (...) {
      for(int j = 0; j < i; ++j) {
        delete arr[j];
      }
      delete[] arr;
    }
  }
  return;
}

int * permyakov::inArr(std::istream & in, const size_t size)
{
  return 0;
}

int ** permyakov::addArr(int ** arrsm, int * arr)
{
  return 0;
}

