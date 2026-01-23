#include <iostream>
int main(int argc, char ** argv)
{
  if (argc != 2) {
    return ;
  }
  size_t size = 0;
  while (std::cin >> size) {
    size_t * array = nullptr;
    try {
      array = new size_t[size];
    } catch (...){
      delete[] array;
      return 1;
    }
    size_t a = 0;
    for (size_t i = 0; i < size; ++i) {
      if (!(std::cin >> a)) {
        delete[] array;
        return 2;
      }
      array[i] = a;
    }
    if (std::cin.eof()) {
    
      return 0;
    } else {
    return 2;
   }
  }
}
