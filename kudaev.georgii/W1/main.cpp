#include <iostream>
#include <cstring>

int main(int argc, char** argv)
{
  if (argc != 2)
  {
    std::cerr << "Invalid number of arguments\n";
    return 4;
  }
  const char* trait = argv[1];
  const char* trait1 = "size";
  const char* trait2 = "sum-negative";
  const char* trait3 = "sum-positive";
  bool is_size = false;
  bool is_sum_negative = false;
  bool is_sum_positive = false;
  if (strcmp(trait, trait1) == 0)
  {
    is_size = true;
  } 
  else if (strcmp(trait, trait2) == 0)
  {
    is_sum_negative = true;
  }
  else if (strcmp(trait, trait3) == 0)
  {
    is_sum_positive = true;
  }
  if (!is_size && !is_sum_negative && !is_sum_positive)
  {
    std::cout << "<NOT SUPPORT>\n";
    return 5;
  }
  int n, count = 0, sumpos = 0, sumneg = 0;
  while (std::cin >> n)
  {
    if (std::cin.fail())
    {
      return 2;
    }
    count++;
    if (n > 0)
    {
      sumpos += n;
    }
    else if (n < 0)
    {
      sumneg += n;
    }
  }
  if (is_size)
  {
    std::cout << count << '\n';
  }
  else if (is_sum_negative)
  {
    std::cout << sumneg << '\n';
  }
  else if (is_sum_positive)
  {
    std::cout << sumpos << '\n';
  }
  return 0;
}
