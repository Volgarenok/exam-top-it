#include <iostream>

bool is_supported(const char * trait)
{
  const char * traits[] = {
    "size", "median", "maxln", "maxseq", "minln", "minseq",
    "negative", "positive", "medianln", "empty",
    "sum-negative", "sum-positive", "average", "sigma",
    "dobsov", "all"
  };
  for (size_t i = 0; i < 16; ++i)
  {
    if (!(std::strcmp(traits[i], trait)))
    {
      return true;
    }
  }
  return false;
}

int main(int argc, char ** argv)
{
  if (argc != 2)
  {
    std::cerr << "incorrect arguments\n";
    return 4;
  }
  size_t cur_count = 0;
  size_t all_numbers_count = 0;
  size_t sum_of_all = 0;
  size_t max_len = 0;
  int * max_seq = nullptr;
  while (std::cin >> cur_count)
  {
    if (!(std::cin))
    {
      std::cerr << "empty input\n";
      return 6;
    }
    max_len = std::max(max_len, cur_count);
    int * nums = new int[cur_count + 1];
    nums[0] = cur_count;
    for (size_t i = 0; i < cur_count; ++i)
    {
      int current = 0;
      if(!(std::cin >> current))
      {
        std::cerr << "incorrect input\n";
        return 2;
      }
      nums[i+1] = current;
      all_numbers_count++;
      sum_of_all += current;
    }
    if (cur_count > max_len)
    {
      delete[] max_seq;
      max_seq = new int[cur_count + 1];
      for (size_t i = 0; i < cur_count + 1; ++i)
      {
        max_seq[i] = nums[i];
      }
    }
  }
}