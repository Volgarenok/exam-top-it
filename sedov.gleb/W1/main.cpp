#include <iostream>
#include <cstddef>

namespace sedov
{
  bool strEqual(const char * a, const char * b);
  int calcSize(int ** a, int * b, int c);
  int calcNeg(int ** a, int * b, int c);
  int calcPos(int ** a, int * b, int c);
}

int main(int argc, char ** argv)
{
  if (argc != 2)
  {
    std::cerr << "Invalid arguments\n";
    return 4;
  }
  const char * t = argv[1];
  if (!sedov::strEqual(t, "size") && !sedov::strEqual(t, "positive") && !sedov::strEqual(t, "negative"))
  {
    std::cerr << "NOT SUPPORT\n";
    return 5;
  }
  int ** sequences = nullptr;
  int * seqSizes = nullptr;
  size_t seqCount = 0, capacity = 0, returnCode = 0;
  bool hasError = false, hasElements = false;
}

bool sedov::strEqual(const char * a, const char * b)
{
  if (a == nullptr || b == nullptr)
  {
    return false;
  }
  size_t i = 0;
  while (a[i] != '\0' && b[i] != '\0')
  {
    if (a[i] != b[i])
    {
      return false;
    }
    ++i;
  }
  return (a[i] == '\0' && b[i] == '\0');
}

int sedov::calcSize(int ** a, int * b, int c)
{
  int size = 0;
  for (int i = 0; i < c; ++i)
  {
    size += b[i];
  }
  return size;
}

int sedov::calcNeg(int ** a, int * b, int c)
{
  int count = 0;
  for (int i = 0; i < c; ++i)
  {
    for (int j = 0; j < b[i]; ++j)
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
  for (int i = 0; i < c; ++i)
  {
    for (int j = 0; j < b[i]; ++j)
    {
      if (a[i][j] > 0)
      {
        ++count;
      }
    }
  }
  return count;
}
