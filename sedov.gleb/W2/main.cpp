#include <iostream>
#include <cstddef>
#include <fstream>

namespace sedov
{
  bool readSequence(std::istream & in, int ** data, int * size);
  void writeSequence(std::ostream & out, int * data, int size);
  int calcSize(int ** sequences, int * sizes, int seqCount);
  int calcNeg(int ** sequences, int * sizes, int seqCount);
  int calcPos(int ** sequences, int * sizes, int seqCount);
}

int main(int argc, char ** argv)
{
}

bool sedov::readSequence(std::istream & in, int ** data, int * size)
{
  int count;
  if (!(in >> count))
  {
    return false;
  }
  * size = count;
  * data = new int[count];
  for (int i = 0; i < count; ++i)
  {
    if (!(in >> (*data)[i]))
    {
      delete[] *data;
      * data = nullptr;
      * size = 0;
      return false;
    }
  }
  return true;
}

void sedov::writeSequence(std::ostream & out, int * data, int size)
{
  out << size;
  for (int i = 0; i < size; ++i)
  {
    out << ' ' << data[i];
  }
  out << '\n';
}

int sedov::calcSize(int ** sequences, int * sizes, int seqCount)
{
  int total = 0;
  for (int i = 0; i < seqCount; ++i)
  {
    total += sizes[i];
  }
  return total;
}

int sedov::calcNeg(int ** sequences, int * sizes, int seqCount)
{
  int count = 0;
  for (int i = 0; i < seqCount; ++i)
  {
    for (int j = 0; j < sizes[i]; ++j)
    {
      if (sequences[i][j] < 0)
      {
        ++count;
      }
    }
  }
  return count;
}

int sedov::calcPos(int ** sequences, int * sizes, int seqCount)
{
  int count = 0;
  for (int i = 0; i < seqCount; ++i)
  {
    for (int j = 0; j < sizes[i]; ++j)
    {
      if (sequences[i][j] > 0)
      {
        ++count;
      }
    }
  }
  return count;
}
