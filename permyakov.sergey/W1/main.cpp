#include <iostream>

namespace permyakov
{
  int ** inArrs(std::istream & in, size_t & size);
  int * inArr(std::istream & in, const size_t size);
  int ** addArr(int ** arrs, size_t & size, int * arr);
  void rmArrs(int ** arrs, const size_t size);
  bool isEq(char * str1, char * str2, size_t size);
}

int main(int argc, char ** argv)
{
  namespace per = permyakov;
  if (argc != 2) {
    std::cerr << "Arg must be one";
    return 4;
  }
  char * treat = argv[1];
  size_t size = 0;
  int ** arrs = nullptr;
  try {
    arrs = per::inArrs(std::cin, size);
  } catch (std::bad_alloc()){
    std::cerr << "Failure then allocate memory";
    return 1;
  } catch (...) {
    if (!std::cin.eof()) {
      std::cerr << "Input must be number";
      return 2;
    }
    std::cerr << "Input cant be empty";
    return 3;
  }
  if (per::isEq(treat, "size", 4)) {
    int ans = 0;
    for(size_t i = 0; i < size; ++i){
      ans += arrs[i][0];
    }
    std::cout << ans;
  } else {
    std::cerr << "Treat not exection";
    per::rmArrs(arrs, size);
    return 5;
  }
  per::rmArrs(arrs, size);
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

void permyakov::rmArrs (int ** arrs, const size_t size)
{
  for(size_t i = 0; i < size; ++i) {
    delete arrs[i];
  }
  delete[] arrs;
}

bool per::isEq(char * str1, char * str2, size_t size2)
{
  for(size_t i = 0; i < size2; ++i) {
    if (str1[i] == '/0') {
      return false;
    }
    if (str1[i] != str[2]) {
      return false;
    }
  }
  if(str1[size2] != '/0'){
    return false;
  }
  return true;
}
