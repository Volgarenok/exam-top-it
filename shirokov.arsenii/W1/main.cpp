#include <iostream>
#include <new>
#include <cstring>

void expand(int ***massive, size_t s, size_t &cap)
{
  size_t newCap = (cap == 0) ? 1 : cap * 2;
  int **tmp = new int *[newCap];
  for (size_t i = 0; i < s; ++i)
  {
    tmp[i] = (*massive)[i];
  }
  delete[] *massive;
  *massive = tmp;
  cap = newCap;
}

int main(int argc, char **argv)
{
  if (argc != 2)
  {
  }
  size_t n = 0;
  int **sequences = nullptr;
  size_t size = 0;
  size_t capacity = 0;
  while (std::cin >> n)
  {
    int *sqn = nullptr;
    try
    {
      sqn = new int[n];
    }
    catch (const std::bad_alloc &)
    {
      std::cerr << "Bad alloc\n";
      for (size_t i = 0; i < size; ++i)
      {
        delete[] sequences[i];
      }
      delete[] sequences;
      return 1;
    }
    size_t i = 0;
    for (; i < n; ++i)
    {
      std::cin >> sqn[i];
      if (std::cin.fail())
      {
        break;
      }
    }
    if (i < n)
    {
      delete[] sqn;
      for (size_t j = 0; j < size; ++j)
      {
        delete[] sequences[j];
      }
      delete[] sequences;
      std::cerr << "\n";
      return 7;
    }

    if (size >= capacity)
    {
      try
      {
        expand(&sequences, size, capacity);
      }
      catch (const std::bad_alloc &)
      {
        std::cerr << "Bad alloc\n";
        for (size_t i = 0; i < size; ++i)
        {
          delete[] sequences[i];
        }
        delete[] sequences;
        return 1;
      }
    }
    sequences[size++] = sqn;
  }
  if (std::strcmp(argv[1], "size") == 0)
  {
    std::cout << size << "\n";
  }
  else if (std::strcmp(argv[1], "maxln") == 0)
  {
  }
  else if (std::strcmp(argv[1], "empty") == 0)
  {
  }
  else
  {
    std::cout << "<NOT SUPPORT>\n";
  }

  for (size_t i = 0; i < size; ++i)
  {
    delete[] sequences[i];
  }
  delete[] sequences;
}
