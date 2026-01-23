#include <iostream>
#include <limits>

namespace goltsov
{
  int* sort(int* a, size_t n)
  {
    for (int i = 0; i < n; ++i)
    {
      for (int j = i; j < n; ++j)
      {
        if (a[j] < a[i])
        {
          int temp = a[i];
          a[i] = a[j];
          a[j] = temp;
        }
      }
    }
    return a;
  }
  double median(int* a, size_t n)
  {
    if (n%2 == 0)
    {
      return (double)(a[n/2] + a[n/2 - 1]) / 2;
    }
    else
    {
      return (double)a[n/2];
    }
  }
  int* resize_with_copy(int* a, int* b, size_t old_n, size_t new_n)
  {
    int* new_a = new int[new_n];
    for (int i = 0; i < old_n; ++i)
    {
      new_a[i] = a[i];
    }
    for (int i = old_n; i < new_n; ++i)
    {
      new_a[i] = b[i - old_n];
    }
    delete a;
    delete b;
    return new_a;
  }
}

int main(int argc, char** argv)
{
  if (argc == 1)
  {
    return 4;
  }
  bool f = 0;
  size_t size = 0;
  int median = 0;
  size_t maxln = 0;
  int* maxseq = nullptr;
  size_t minln = std::numeric_limits< int >::max();
  int* minseq = nullptr;
  size_t negative = 0;
  size_t positive = 0;
  size_t medianln = 0;
  size_t empty = 0;
  int sum_negative = 0;
  int sum_positive = 0;
  int average = 0;
  int sigma = 0;
  size_t dobsov = 0;
  int* all_el = nullptr;
  while(1)
  {
    size_t n = 0;
    if (!std::cin >> n)
    {
      if (std::cin.eof())
      {
        if (f)
        {
          break;
        }
        else
        {
          return 6;
        }
      }
      else
      {
        return 2;
      }
    }
    f = 1;
    size += n;
    int* mas = nullptr;
    try
    {
      int* mas = new int[n];
    }
    catch (...)
    {
      return 1;
    }
    for (int i = 0; i < n; ++i)
    {
      if (!std::cin >> mas[i])
      {
        if (std::cin.eof())
        {
          if (i == 0)
          {
            return 3;
          }
          else
          {
            return 7;
          }
        }
        return 2;
      }
    }
    goltsov::resize_with_copy(all_el, mas, size - n, size);
  }
  median = goltsov::median(goltsov::sort(all_el, size), size);
}
