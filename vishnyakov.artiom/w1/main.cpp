#include <iostream>

int main(char *argv)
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

  if (argv == "size")
  {
    std::cout << num << '\n';
    return 0;
  }
  else if (argv == "median")
  {
    if (num % 2 == 1)
    {
      std::cout << nums[num / 2 + 1] << '\n';
    }
    else
    {
      std::cout << (nums[num / 2] + nums [num / 2 + 1]) / 2 << "\n";
    }
    return 0;
  }
}