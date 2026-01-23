#include <iostream>
#include <cstddef>

namespace sedov
{
  int calcSize(int ** a, int * b, int c);
  int calcNeg(int ** a, int * b, int c);
  int calcPos(int ** a, int * b, int c);
}

int main(int argc, char ** argv)
{
}

int sedov::calcSize(int ** a, int * b, int c)
{
  int size = 0;
  for (size_t i = 0; i < c; ++i)
  {
    size += b[i];
  }
  return size;
}

int sedov::calcNeg(int ** a, int * b, int c)
{
  int count = 0;
  for (size_t i = 0; i < c; ++i)
  {
    for (size_t j = 0; j < b[i]; ++j)
    {
      if (a[i][j] < 0)
      {
        ++count;
      }
    }
  }
  return count;
}

int sedov::calcPos(int ** a, int * b, int c)
{
  int count = 0;
  for (size_t i = 0; i < c; ++i)
  {
    for (size_t j = 0; j < b[i]; ++j)
    {
      if (a[i][j] > 0)
      {
        ++count;
      }
    }
  }
  return count;
}
