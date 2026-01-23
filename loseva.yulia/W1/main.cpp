#include <iostream>
#include <string>
#include <cstdio>
#include <cmath>
#include <algorithm>

namespace loseva
{
  struct Sequence
  {
    int* data = nullptr;
    size_t size = 0;

    void clear()
    {
      delete[] data;
      data = nullptr;
    }
  };

  struct Collection
  {
    Sequence* items = nullptr;
    size_t count = 0;
    long long totalElements = 0;

    ~Collection()
    {
      if (items)
      {
        for (size_t i = 0; i < count; ++i)
        {
          items[i].clear();
        }
        delete[] items;
      }
    }

    int add(int* d, size_t s)
    {
      Sequence* next = new(std::nothrow) Sequence[count + 1];
      if (!next)
      {
        delete[] d;
        return 1;
      }
      for (size_t i = 0; i < count; ++i)
      {
        next[i] = items[i];
      }
      delete[] items;
      items = next;
      items[count].data = d;
      items[count].size = s;
      count++;
      totalElements += s;
      return 0;
    }
  };

  int cmpInt(const void* a, const void* b)
  {
    int arg1 = *(const int*)a;
    int arg2 = *(const int*)b;
    return (arg1 > arg2) - (arg1 < arg2);
  }

  int readInput(Collection& col)
  {
    int nInt;
    bool anyInput = false;
    while (std::cin >> nInt)
    {
      anyInput = true;
      if (nInt < 0)
      {
        return 2;
      }
      size_t n = static_cast<size_t>(nInt);
      int* buf = nullptr;
      if (n > 0)
      {
        buf = new(std::nothrow) int[n];
        if (!buf)
        {
          return 1;
        }
      }
      for (size_t i = 0; i < n; ++i)
      {
        if (!(std::cin >> buf[i]))
        {
          delete[] buf;
          if (std::cin.eof())
          {
            return 7;
          }
          return 2;
        }
      }
      if (col.add(buf, n) != 0)
      {
        return 1;
      }
    }
    if (!anyInput)
    {
      return 6;
    }
    if (col.totalElements == 0)
    {
      return 3;
    }
    return 0;
  }

  int calculate(const Collection& col, const std::string& trait)
  {
    if (trait == "size")
    {
      std::cout << col.totalElements << std::endl;
    }
    else if (trait == "minln")
    {
      size_t res = col.items[0].size;
      for (size_t i = 1; i < col.count; ++i)
      {
        if (col.items[i].size < res)
        {
          res = col.items[i].size;
        }
      }
      std::cout << res << std::endl;
    }
    else if (trait == "average")
    {
      long long s = 0;
      for (size_t i = 0; i < col.count; ++i)
      {
        for (size_t j = 0; j < col.items[i].size; ++j)
        {
          s += col.items[i].data[j];
        }
      }
      std::printf("%.2f\n", (double)s / col.totalElements);
    }
    else
    {
      std::cerr << "Unknown trait" << std::endl;
      return 5;
    }
    return 0;
  }
}

int main(int argc, char* argv[])
{
  if (argc != 2)
  {
    return 4;
  }
  loseva::Collection col;
  int status = loseva::readInput(col);
  if (status != 0)
  {
    return status;
  }
  return loseva::calculate(col, argv[1]);
}
