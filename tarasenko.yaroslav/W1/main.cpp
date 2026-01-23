#include <iostream>
#include <cstring>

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
  const char * trait = argv[1];
  if (!is_supported(trait))
  {
    std::cerr << "<NOT SUPPORT>\n";
    return 5;
  }
  int * temp_arr = nullptr;
  int * all_nums = nullptr;
  size_t count_of_empty = 0;
  size_t cur_count = 0;
  size_t all_numbers_count = 0;
  int sum_of_all = 0;
  size_t max_len = 0;
  size_t min_len = 100000000;
  size_t negative_count = 0;
  size_t positive_count = 0;
  int sum_of_negative = 0;
  int sum_of_positive = 0;
  int * max_seq = nullptr;
  int * min_seq = nullptr;
  while (std::cin >> cur_count)
  {
    if (!(std::cin))
    {
      std::cerr << "empty input\n";
      delete[] all_nums;
      delete[] temp_arr;
      delete[] max_seq;
      delete[] min_seq;
      return 6;
    }
    if (cur_count == 0)
    {
      count_of_empty++;
    }
    max_len = std::max(max_len, cur_count);
    min_len = std::min(min_len, cur_count);
    int * nums = nullptr;
    try{
    nums = new int[cur_count + 1];
    } catch (...)
    {
      delete[] all_nums;
      delete[] temp_arr;
      delete[] max_seq;
      delete[] min_seq;
      return 1;
    }
    nums[0] = cur_count;
    try{
      temp_arr = new int[all_numbers_count];
    } catch (...)
    {
      delete[] all_nums;
      delete[] temp_arr;
      delete[] max_seq;
      delete[] min_seq;
      return 1;
    }
    for (size_t i = 0; i < all_numbers_count; ++i)
    {
      all_nums[i] = temp_arr[i];
    }
    delete[] all_nums;
    all_nums = new int[cur_count + all_numbers_count];
    for (size_t i = 0; i < all_numbers_count; ++i)
    {
      temp_arr[i] = all_nums[i];
    }
    delete[] temp_arr;
    for (size_t i = 0; i < cur_count; ++i)
    {
      int current = 0;
      if((std::cin >> current).eof())
      {
        std::cerr << "unexpected eof\n";
        return 7;
      }
      if (std::cin.fail())
      {
        std::cerr << "incorrect input\n";
        return 2;
      }
      if (current < 0)
      {
        negative_count++;
        sum_of_negative += current;
      }
      if (current > 0)
      {
        positive_count++;
        sum_of_positive += current;
      }
      nums[i+1] = current;
      all_numbers_count++;
      sum_of_all += current;
    }
    if (cur_count > max_len)
    {
      delete[] max_seq;
      try{
      max_seq = new int[cur_count + 1];
      } catch (...)
      {
        return 1;
      }
      for (size_t i = 0; i < cur_count + 1; ++i)
      {
        max_seq[i] = nums[i];
      }
    }
    if (cur_count < min_len)
    {
      delete[] min_seq;
      try {
      min_seq = new int[cur_count + 1];
      } catch (...)
      {
        return 1;
      }
      for (size_t i = 0; i < cur_count + 1; ++i)
      {
        min_seq[i] = nums[i];
      }
    }
    delete[] nums;
  }
  if (std::strcmp(trait, "size") == 0)
  {
    std::cout << all_numbers_count << "\n";
  } else if (std::strcmp(trait, "maxln") == 0)
  {
    std::cout << max_len << "\n";
  } else if (std::strcmp(trait, "minln") == 0)
  {
    std::cout << min_len << "\n";
  } else if (std::strcmp(trait, "maxseq") == 0)
  {
    for (size_t i = 0; i < max_len; ++i)
    {
      std::cout << max_seq[i] << " ";
    }
    std::cout << "\n";
  } else if (std::strcmp(trait, "minseq") == 0)
  {
    for (size_t i = 0; i < min_len; ++i)
    {
      std::cout << min_seq[i] << " ";
    }
    std::cout << "\n";
  } else if (std::strcmp(trait, "negative"))
  {
    std::cout << negative_count << "\n";
  } else if (std::strcmp(trait, "positive"))
  {
    std::cout << positive_count << "\n";
  } else if (std::strcmp(trait, "empty"))
  {
    std::cout << count_of_empty << "\n";
  } else if (std::strcmp(trait, "sum-negative"))
  {
    std::cout << sum_of_negative << "\n";
  } else if (std::strcmp(trait, "sum-positive"))
  {
    std::cout << sum_of_positive << "\n";
  } else if (std::strcmp(trait, "average"))
  {
    std::cout << sum_of_all / all_numbers_count << "\n";
  }
  delete all_nums;
  delete[] temp_arr;
  delete[] max_seq;
  delete[] min_seq;
}
