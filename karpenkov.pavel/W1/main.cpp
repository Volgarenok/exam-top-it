#include <iostream>

int main(int argc, char **argv)
{
  if (argc != 2) {
    std::cerr << "Ошибка: требуется ровно один аргумент" << std::endl;
    return 4;
  }
}
