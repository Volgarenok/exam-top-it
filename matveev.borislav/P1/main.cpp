#include <iostream>

int main()
{
  long long x = 0;
  std::size_t count = 0, res = 0;

  while (std::cin >> x)
  {
    ++count;
    res+=x;
  }

  std::cout << count << "\n" << res << "\n";
}
