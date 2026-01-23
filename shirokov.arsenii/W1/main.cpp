#include <iostream>
#include <new>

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
  (void) argc;
  (void) argv;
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

    for (size_t i = 0; i < n; ++i)
    {
      std::cin >> sqn[i];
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

  for (size_t i = 0; i < size; ++i)
  {
    delete[] sequences[i];
  }
  delete[] sequences;
}
