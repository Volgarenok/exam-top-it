#include <iostream>
#include <vector>
#include <forward_list>
int main(int argc, char **argv)
{
  std::string trait = argv[1];
  int count;

  while (std::cin >> count) {
    std::vector< int > seq(count);
    for (int i = 0; i < count; ++i) {
      std::cin >> seq[i];
    }
    return 0;
  }
}
