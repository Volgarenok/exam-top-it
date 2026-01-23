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
  int calculateSize(int** sequences, int* sizes, int seqCount)
  {
    int total = 0;
    for (int i = 0; i < seqCount; ++i)
    {
      total += sizes[i];
    }
    return total;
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
  for (int i = 0; i < inputFileCount; ++i)
  {
    std::ifstream inFile(inputFileNames[i]);
    if (!inFile)
    {
      std::cerr << "Failed to open input file: " << inputFileNames[i] << '\n';
      anyFileFailed = true;
      continue;
    }
    bool fileHasData = false;
    while (true)
    {
      int* data = nullptr;
      int size = 0;
      if (!vasyakin::readSequence(inFile, &data, &size))
      {
        if (inFile.eof())
        {
          break;
        }
        else
        {
          incompleteSequence = true;
          break;
        }
      }
      fileHasData = true;
      anyFileEmpty = false;
      allSequences[seqCount] = data;
      seqSizes[seqCount] = size;
      seqCount++;
      if (seqCount >= 1000)
      {
        std::cerr << "Too many sequences\n";
        incompleteSequence = true;
        break;
      }
    }
    inFile.close();
  }
  std::ofstream outFile(outputFileName);
  if (!outFile)
  {
    std::cerr << "Failed to open output file\n";
    vasyakin::freeSequences(allSequences, seqSizes, seqCount);
    return 11;
  }
  for (int i = 0; i < seqCount; ++i)
  {
    vasyakin::writeSequence(outFile, allSequences[i], seqSizes[i]);
  }
  outFile.close();
  if (anyFileFailed)
  {
    vasyakin::freeSequences(allSequences, seqSizes, seqCount);
    return 11;
  }
  if (anyFileEmpty)
  {
    vasyakin::freeSequences(allSequences, seqSizes, seqCount);
    return 12;
  }
   if (incompleteSequence)
   {
    vasyakin::freeSequences(allSequences, seqSizes, seqCount);
    return 13;
   }
   if (seqCount == 0)
   {
     vasyakin::freeSequences(allSequences, seqSizes, seqCount);
     return 3;
   }
   int result = 0;
   if (strcmp(trait, "size") == 0)
   {
     result = vasyakin::calculateSize(allSequences, seqSizes, seqCount);
    }
    else if (strcmp(trait, "negative") == 0)
    {
      result = vasyakin::calculateNegative(allSequences, seqSizes, seqCount);
    }
    else if (strcmp(trait, "positive") == 0)
    {
      result = vasyakin::calculatePositive(allSequences, seqSizes, seqCount);
    }
    std::cout << result << '\n';
    vasyakin::freeSequences(allSequences, seqSizes, seqCount);
    return 0;
}