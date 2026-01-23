#include <iostream>

namespace studilova {
  bool isEqual(const char* a, const char* b);
  int totalSize(size_t totalElements);
  int minLength(size_t* sizes, size_t count);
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
  
  if (!isSize && !isMinln)
  {
    std::cout << "<NOT SUPPORT>\n";
    return 5;
  }
  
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
      return 2;
    }

    int value = 0;
    for (size_t i = 0; i < size; ++i)
    {
      std::cin >> value;
      if (std::cin.fail())
      {
        std::cerr << "Failed to read number\n";
        return 2;
      }
    }
    totalElements += size;
  }

  if (totalElements == 0)
  {
    std::cerr << "No elements\n";
    return 3;
  }
  
  std::cout << totalElements << "\n";
  return 0;
}