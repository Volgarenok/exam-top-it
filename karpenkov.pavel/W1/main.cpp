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
    std::cout << "<not supported>" << std::endl;
    return 5;
  }
}
