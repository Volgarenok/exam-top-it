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
  
}