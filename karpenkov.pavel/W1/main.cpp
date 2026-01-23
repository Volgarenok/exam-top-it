#include <iostream>

int main(int argc, char **argv)
{
  if (argc != 2) {
    std::cerr << "Ошибка: требуется ровно один аргумент" << std::endl;
    return 4;
  }
  std::string trait = argv[1];
  bool is_supported = false;
  if (trait == "size" || trait == "negative" || trait == "positive" ||
       trait == "average" || trait == "maxln" || trait == "minln" || trait == "all") {
    is_supported = true;
  }
  if (!is_supported) {
    std::cout << "<NOT SUPPORT>" << std::endl;
    return 5;
  }
  size_t count;
  if (!(std::cin >> count)) {
    if (std::cin.eof()) {
      std::cerr << "Ввод пуст" << std::endl;
      return 6;
    }
    std::cerr << "Ошибка чтения размера" << std::endl;
    return 2;
  }

  return 0;
}
