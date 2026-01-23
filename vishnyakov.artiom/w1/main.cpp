#include <iostream>

int main()
{
  int num = 0;
  size_t size = 0, i = 0;
  std::cin >> size;
  int *nums = new int[size];
  for (size_t i = 0; i < size; ++i)
  {
    if (!(std::cin >> nums[i]))
    {
      std::cerr << "Memory allocation failed\n";
      delete[] nums;
      return 1;
    }
  }
}