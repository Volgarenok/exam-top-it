#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cstring>

namespace vasyakin
{
  bool readSequence(std::istream& in, int** data, int* size)
  {
    int count;
    if (!(in >> count))
    {
      return false;
    }
    *size = count;
    *data = new int[count];
    for (int i = 0; i < count; ++i)
    {
      if (!(in >> (*data)[i]))
      {
        delete[] *data;
        *data = nullptr;
        *size = 0;
        return false;
      }
    }
    return true;
  }
  void writeSequence(std::ostream& out, int* data, int size)
  {
    out << size;
    for (int i = 0; i < size; ++i)
    {
      out << ' ' << data[i];
    }
    out << '\n';
  }
  int calculateNegative(int** sequences, int* sizes, int seqCount)
  {
    int count = 0;
    for (int i = 0; i < seqCount; ++i)
    {
      for (int j = 0; j < sizes[i]; ++j)
      {
        if (sequences[i][j] < 0) ++count;
      }
    }
    return count;
  }
  int calculatePositive(int** sequences, int* sizes, int seqCount)
  {
    int count = 0;
    for (int i = 0; i < seqCount; ++i)
    {
      for (int j = 0; j < sizes[i]; ++j)
      {
        if (sequences[i][j] > 0) ++count;
      }
    }
    return count;
  }
  void freeSequences(int** sequences, int* sizes, int seqCount)
  {
    for (int i = 0; i < seqCount; ++i)
    {
      delete[] sequences[i];
    }
    delete[] sequences;
    delete[] sizes;
  }
}