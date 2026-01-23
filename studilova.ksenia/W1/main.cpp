#include <iostream>

namespace studilova {
  bool isEqual(const char* a, const char* b);
  int totalSize(size_t totalElements);
  int minLength(size_t* sizes, size_t count);
  int maxLength(size_t* sizes, size_t count);
}

bool studilova::isEqual(const char* a, const char* b)
{
  int i = 0;
  while (a[i] != '\0' && b[i] != '\0')
  {
    if (a[i] != b[i])
    {
      return false;
    }
    i++;
  }
  return (a[i] == '\0' && b[i] == '\0');
}

int studilova::totalSize(size_t totalElements)
{
  return totalElements;
}

int studilova::minLength(size_t* sizes, size_t count)
{
  if (count == 0)
  {
    return 0;
  }

  size_t minLength = sizes[0];

  for (size_t i = 1; i < count; ++i)
  {
    if (sizes[i] < minLength)
    {
      minLength = sizes[i];
    }
  }

  return minLength;
}

int studilova::maxLength(size_t* sizes, size_t count)
{
  if (count == 0)
  {
    return 0;
  }
  
  size_t maxLength = sizes[0];
  
  for (size_t i = 1; i < count; ++i)
  {
    if (sizes[i] > maxLength)
    {
      maxLength = sizes[i];
    }
  }
  
  return maxLength;
}

int main(int argc, char* argv[])
{
  if (argc != 2)
  {
    std::cerr << "Incorrect number of arguments\n";
    return 4;
  }

  const char* trait = argv[1];

  bool isSize = studilova::isEqual(trait, "size");
  bool isMinln = studilova::isEqual(trait, "minln");
  bool isMaxln = studilova::isEqual(trait, "maxln");

  if (!isSize && !isMinln && !isMaxln)
  {
    std::cout << "<NOT SUPPORT>\n";
    return 5;
  }

  const size_t firstCapacity = 10;
  int** sequences = new int*[firstCapacity];
  size_t* sizes = new size_t[firstCapacity];

  size_t capacity = firstCapacity;
  size_t count = 0;
  size_t totalElements = 0;

  while (std::cin)
  {
    size_t size = 0;
    std::cin >> size;

    if (std::cin.eof())
    {
      break;
    }

    if (std::cin.fail())
    {
      std::cerr << "Failed to read number\n";
      for (size_t i = 0; i < count; ++i)
      {
        delete[] sequences[i];
      }
      delete[] sequences;
      delete[] sizes;
      return 2;
    }

    int* currentSequence = nullptr;
    if (size > 0)
    {
      currentSequence = new int[size];
    }
    else
    {
      currentSequence = new int[1];
    }

    for (size_t i = 0; i < size; ++i)
    {
      std::cin >> currentSequence[i];
      if (std::cin.fail())
      {
        delete[] currentSequence;
        std::cerr << "Failed to read number\n";
        for (size_t j = 0; j < count; ++j)
        {
          delete[] sequences[j];
        }
        delete[] sequences;
        delete[] sizes;
        return 2;
      }
    }

    if (count >= capacity)
    {
      size_t newCapacity = capacity * 2;
      int** newSequences = new int*[newCapacity];
      size_t* newSizes = new size_t[newCapacity];

      for (size_t i = 0; i < count; ++i)
      {
        newSequences[i] = sequences[i];
        newSizes[i] = sizes[i];
      }

      delete[] sequences;
      delete[] sizes;

      sequences = newSequences;
      sizes = newSizes;
      capacity = newCapacity;
    }

    sequences[count] = currentSequence;
    sizes[count] = size;
    count++;
    totalElements += size;
  }

  if (count == 0 && totalElements == 0)
  {
    delete[] sequences;
    delete[] sizes;
    std::cerr << "Empty input\n";
    return 6;
  }

  int result = 0;

  if (isSize)
  {
    if (totalElements == 0)
    {
      for (size_t i = 0; i < count; ++i)
      {
        delete[] sequences[i];
      }
      delete[] sequences;
      delete[] sizes;
      std::cerr << "No elements\n";
      return 3;
    }
    result = studilova::totalSize(totalElements);
  }
  else if (isMinln)
  {
    if (count == 0)
    {
      delete[] sequences;
      delete[] sizes;
      std::cerr << "No elements\n";
      return 3;
    }
    result = studilova::minLength(sizes, count);
  }
  else if (isMaxln)  // ← ДОБАВИТЬ ЭТОТ БЛОК
  {
    if (count == 0)
    {
      delete[] sequences;
      delete[] sizes;
      std::cerr << "No elements\n";
      return 3;
    }
    result = studilova::maxLength(sizes, count);
  }

  std::cout << result << "\n";

  for (size_t i = 0; i < count; ++i)
  {
    delete[] sequences[i];
  }
  delete[] sequences;
  delete[] sizes;

  return 0;
}
