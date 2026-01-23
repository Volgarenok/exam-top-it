#include <iostream>
#include <cstddef>

namespace sedov
{
  bool strEqual(const char * a, const char * b);
  int calcSize(const int * b, size_t c);
  int calcNeg(int ** a, const int * b, size_t c);
  int calcPos(int ** a, const int * b, size_t c);
}

int main(int argc, char ** argv)
{
  if (argc != 2)
  {
    std::cerr << "Invalid arguments\n";
    return 4;
  }
  const char * t = argv[1];
  bool r = !sedov::strEqual(t, "size");
  r = r && !sedov::strEqual(t, "positive");
  r = r && !sedov::strEqual(t, "negative");
  if (r)
  {
    std::cerr << "NOT SUPPORT\n";
    return 5;
  }
  if (std::cin.eof())
  {
    std::cerr << "Inout is empty\n";
    return 6;
  }
  int ** sequences = nullptr;
  int * seqSizes = nullptr;
  size_t seqCount = 0, capacity = 0;
  int returnCode = 0;
  bool hasError = false, hasElements = false;

  int count = 0;
  while (std::cin >> count)
  {
    if (count < 0)
    {
      std::cerr << "Invalid sequence size\n";
      hasError = true;
      returnCode = 2;
      break;
    }

    if (seqCount >= capacity)
    {
      size_t newCapacity = (capacity == 0) ? 4 : capacity * 2;
      int ** newSequences = new int * [newCapacity];
      for (size_t i = 0; i < seqCount; ++i)
      {
        newSequences[i] = sequences[i];
      }
      if (sequences)
      {
        delete[] sequences;
      }
      sequences = newSequences;
      int * newSeqSizes = new int[newCapacity];
      for (size_t i = 0; i < seqCount; ++i)
      {
        newSeqSizes[i] = seqSizes[i];
      }
      if (seqSizes)
      {
        delete[] seqSizes;
      }
      seqSizes = newSeqSizes;
      capacity = newCapacity;
    }
    try
    {
      sequences[seqCount] = new int[count];
    }
    catch (const std::bad_alloc & e)
    {
      std::cerr << "Memory failed\n";
      hasError = true;
      returnCode = 1;
      break;
    }
    seqSizes[seqCount] = count;
    if (count > 0)
    {
      hasElements = true;
    }
    bool seqError = false;
    for (int i = 0; i < count; ++i)
    {
      if (!(std::cin >> sequences[seqCount][i]))
      {
        std::cerr << "Failed to read element\n";
        hasError = true;
        seqError = true;
        returnCode = 2;
        break;
      }
    }
    if (seqError)
    {
      delete[] sequences[seqCount];
      break;
    }
    seqCount++;
  }

  if (!hasError && std::cin.eof() && count > 0)
  {
    std::cerr << "Incomplete seq at EOF\n";
    hasError = true;
    returnCode = 7;
  }
  else if (!hasError && !std::cin.eof() && std::cin.fail())
  {
    std::cerr << "Input error\n";
    hasError = true;
    returnCode = 2;
  }
  if (!hasError && !hasElements)
  {
    std::cerr << "No elements in input\n";
    returnCode = 3;
    hasError = true;
  }

  int result = 0;
  if (!hasError)
  {
    if (sedov::strEqual(t, "size"))
    {
      result = sedov::calcSize(seqSizes, seqCount);
    }
    else if (sedov::strEqual(t, "negative"))
    {
      result = sedov::calcNeg(sequences, seqSizes, seqCount);
    }
    else if (sedov::strEqual(t, "positive"))
    {
      result = sedov::calcPos(sequences, seqSizes, seqCount);
    }
    std::cout << result << "\n";
  }

  if (sequences)
  {
    for (size_t i = 0; i < seqCount; ++i)
    {
      delete[] sequences[i];
    }
    delete[] sequences;
  }
  delete[] seqSizes;
  return returnCode;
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

int sedov::calcSize(const int * b, size_t c)
{
  int size = 0;
  for (size_t i = 0; i < c; ++i)
  {
    size += b[i];
  }
  return size;
}

int sedov::calcNeg(int ** a, const int * b, size_t c)
{
  int count = 0;
  for (size_t i = 0; i < c; ++i)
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

int sedov::calcPos(int ** a, const int * b, size_t c)
{
  int count = 0;
  for (size_t i = 0; i < c; ++i)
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
