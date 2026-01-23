#include <iostream>

int main()
{
  int ** numbers = nullptr;
  while (std::cin) {
    size_t line_count = 0;
    std::cin >> line_count;
    int * line_numbers = new int[line_count];
    for (size_t i = 0; i < line_count; ++i) {
      int n = 0;
      std::cin >> n;
      line_numbers[i] = n;
    }
  }
}
