#include <iostream>
#include <string>
#include <cstdio>
#include <cmath>
#include <algorithm>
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
      for (size_t i = 0; i < count; ++i) items[i].clear();
      delete[] items;
    }
  }
  int add(int* d, size_t s)
  {
    Sequence* next = new(std::nothrow) Sequence[count + 1];
    if (!next)
    {
      delete[] d;
      std::cerr << "Memory allocation failed" << std::endl;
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
  if (arg1 < arg2)
  {
    return -1;
  }
  if (arg1 > arg2)
  {
    return 1;
  }
  return 0;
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
      std::cerr << "Invalid sequence size" << std::endl;
      return 2;
    }
    size_t n = static_cast<size_t>(nInt);
    int* buf = (n > 0) ? new(std::nothrow) int : nullptr;
    if (n > 0 && !buf)
    {
      return 1;
    }
    for (size_t i = 0; i < n; ++i)
    {
      if (!(std::cin >> buf[i]))
      {
        delete[] buf;
        std::cerr << "Unexpected input error" << std::endl;
        return std::cin.eof() ? 7 : 2;
      }
    }
    int addStatus = col.add(buf, n);
    if (addStatus != 0) return addStatus;
  }
  if (!anyInput)
  {
    std::cerr << "Input is empty" << std::endl;
    return 6;
  }
  if (col.totalElements == 0)
  {
    std::cerr << "No elements provided" << std::endl;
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
  else if (trait == "median")
  {
    int* all = new int[col.totalElements];
    size_t idx = 0;
    for (size_t i = 0; i < col.count; ++i)
    {
      for (size_t j = 0; j < col.items[i].size; ++j)
      {
        all[idx++] = col.items[i].data[j];
      }
    }
    std::qsort(all, col.totalElements, sizeof(int), cmpInt);
    if (col.totalElements % 2 == 1)
    {
      std::cout << all[col.totalElements / 2] << std::endl;
    }
    else
    {
      double medianValue = (all[col.totalElements / 2 - 1] + all[col.totalElements / 2]) / 2.0;
      std::printf("%.1f\n", medianValue);
    }
    delete[] all;
  }
  else if (trait == "maxln")
  {
    size_t res = 0;
    for (size_t i = 0; i < col.count; ++i)
    {
      if (col.items[i].size > res)
      {
        res = col.items[i].size;
      }
    }
    std::cout << res << std::endl;
  }
  else if (trait == "maxseq")
  {
    size_t b = 0;
    for (size_t i = 1; i < col.count; ++i)
    {
      if (col.items[i].size > col.items[b].size)
      {
        b = i;
      }
    }
    std::cout << col.items[b].size;
    for (size_t j = 0; j < col.items[b].size; ++j)
    {
      std::cout << " " << col.items[b].data[j];
    }
    std::cout << std::endl;
  }
  else if (trait == "minln")
  {
    size_t res = col.items.size;
    for (size_t i = 1; i < col.count; ++i)
    {
      if (col.items[i].size < res)
      {
        res = col.items[i].size;
      }
    }
    std::cout << res << std::endl;
  }
  else if (trait == "minseq")
  {
    size_t b = 0;
    for (size_t i = 1; i < col.count; ++i)
    {
      if (col.items[i].size < col.items[b].size)
      {
        b = i;
      }
    }
    std::cout << col.items[b].size;
    for (size_t j = 0; j < col.items[b].size; ++j)
    {
      std::cout << " " << col.items[b].data[j];
    }
    std::cout << std::endl;
  } else if (trait == "negative") {
    long long c = 0;
    for (size_t i = 0; i < col.count; ++i)
    {
      for (size_t j = 0; j < col.items[i].size; ++j)
      {
        if (col.items[i].data[j] < 0)
        {
          c++;
        }
      }
    }
    std::cout << c << std::endl;
  } else if (trait == "positive") {
    long long c = 0;
    for (size_t i = 0; i < col.count; ++i)
    {
      for (size_t j = 0; j < col.items[i].size; ++j)
      {
        if (col.items[i].data[j] > 0)
        {
          c++;
        }
      }
    }
    std::cout << c << std::endl;
  } else if (trait == "medianln") {
    int* lens = new int[col.count];
    for (size_t i = 0; i < col.count; ++i)
    {
      lens[i] = static_cast<int>(col.items[i].size);
    }
    std::qsort(lens, col.count, sizeof(int), cmpInt);
    if (col.count % 2 == 1)
    {
      std::cout << lens[col.count / 2] << std::endl;
    }
    else
    {
      double medianLnValue = (lens[col.count / 2 - 1] + lens[col.count / 2]) / 2.0;
      std::printf("%.1f\n", medianLnValue);
    }
    delete[] lens;
  } else if (trait == "empty") {
    size_t c = 0;
    for (size_t i = 0; i < col.count; ++i)
    {
      if (col.items[i].size == 0)
      {
        c++;
      }
    }
    std::cout << c << std::endl;
  } else if (trait == "sum-negative") {
    long long s = 0;
    for (size_t i = 0; i < col.count; ++i)
    {
      for (size_t j = 0; j < col.items[i].size; ++j)
      {
        if (col.items[i].data[j] < 0)
        {
          s += col.items[i].data[j];
        }
      }
    }
    std::cout << s << std::endl;
  } else if (trait == "sum-positive") {
    long long s = 0;
    for (size_t i = 0; i < col.count; ++i)
    {
      for (size_t j = 0; j < col.items[i].size; ++j)
      {
        if (col.items[i].data[j] > 0)
        {
          s += col.items[i].data[j];
        }
      }
    }
    std::cout << s << std::endl;
  } else if (trait == "average") {
    long long s = 0;
    for (size_t i = 0; i < col.count; ++i)
    {
      for (size_t j = 0; j < col.items[i].size; ++j)
      {
        s += col.items[i].data[j];
      }
    }
    double averageValue = (double)s / col.totalElements;
    std::printf("%.2f\n", averageValue);
  } else if (trait == "sigma") {
    double s1 = 0, s2 = 0;
    for (size_t i = 0; i < col.count; ++i)
    {
      for (size_t j = 0; j < col.items[i].size; ++j)
      {
        s1 += col.items[i].data[j];
        s2 += (double)col.items[i].data[j] * col.items[i].data[j];
      }
    }
    double avg = s1 / col.totalElements;
    double sigmaValue = std::sqrt(s2 / col.totalElements - avg * avg);
    std::printf("%.2f\n", sigmaValue);
  }
  else if (trait == "dobsov")
  {
    int c = 0;
    for (size_t i = 0; i < col.count; ++i)
    {
      long long s = 0;
      for (size_t j = 0; j < col.items[i].size; ++j)
      {
        s += col.items[i].data[j];
      }
      if (s < 61)
      {
        c++;
      }
    }
    std::cout << c << std::endl;
  }
  else if (trait == "all")
  {
    const char* l[] = {"size", "median", "maxln", "maxseq", "minln", "minseq", "negative", "positive", "medianln", "empty", "sum-negative", "sum-positive", "average", "sigma", "dobsov"};
    for (size_t i = 0; i < 15; ++i)
    {
      std::cout << l[i] << ": ";
      calculate(col, l[i]);
    }
  }
  else
  {
    std::cerr << "Unknown trait" << std::endl;
    return 5;
  }
  return 0;
}

int main(int argc, char* argv[])
{
  if (argc != 2)
  {
    std::cerr << "Usage: ./lab trait" << std::endl;
    return 4;
  }
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(NULL);
  Collection col;
  int readStatus = readInput(col);
  if (readStatus != 0) {
    return readStatus;
  }
  int calcStatus = calculate(col, argv[1]);
  if (calcStatus != 0) {
    return calcStatus;
  }
  return 0;
}
