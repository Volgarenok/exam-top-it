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
int main(int argc, char* argv[])
{
  if (argc < 4)
  {
    std::cerr << "Usage: ./lab trait output input1 [input2 ...]\n";
    return 4;
  }
  char* trait = argv[1];
  char* outputFileName = argv[2];
  if (strcmp(trait, "size") != 0 && strcmp(trait, "negative") != 0 && strcmp(trait, "positive") != 0)
  {
    std::cout << "<NOT SUPPORT>\n";
    std::ofstream outFile(outputFileName);
    if (!outFile)
    {
      std::cerr << "Failed to open output file\n";
      return 11;
    }
      outFile.close();
      return 5;
  }
  int inputFileCount = argc - 3;
  char** inputFileNames = argv + 3;
  int** allSequences = new int*[1000];
  int* seqSizes = new int[1000];
  int seqCount = 0;
  bool anyFileFailed = false;
  bool anyFileEmpty = true;
  bool incompleteSequence = false;
}