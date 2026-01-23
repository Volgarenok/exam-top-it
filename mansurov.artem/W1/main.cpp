#include <iostream>
namespace mansurov
{
    size_t calculateSize();
    void calculateNegativePositive(size_t& negativeCount, size_t& positiveCount, bool& hasAnyElement);
}

using namespace mansurov;
int main(int argc, char* argv[])
{
  if (argc != 2)
  {
    std::cerr << "Invalid number of arguments\n";
    return 4;
  }

  std::string trait = argv[1];

  bool isSize = (trait == "size");
  bool isNegative = (trait == "negative");
  bool isPositive = (trait == "positive");

  if (!isSize && !isNegative && !isPositive)
  {
    std::cout << "<NOT SUPPORT>\n";
    return 5;
  }

  try
  {
    if (isSize)
    {
      std::cin.clear();
      std::cin.seekg(0);
      
      size_t totalSize = calculateSize();
      if (totalSize == 0 && std::cin.fail())
      {
        return 2;
      }
      if (totalSize == 0)
      {
        std::cerr << "No elements found\n";
        return 6;
      }
      std::cout << totalSize << "\n";
    }
    else
    {
      size_t negativeCount = 0;
      size_t positiveCount = 0;
      bool hasAnyElement = false;

      calculateNegativePositive(negativeCount, positiveCount, hasAnyElement);

      if (std::cin.fail())
      {
        return 2;
      }

      if (!hasAnyElement)
      {
        std::cerr << "No elements found\n";
        return 6;
      }

      if (isNegative)
      {
        std::cout << negativeCount << "\n";
      }
      else
      {
        std::cout << positiveCount << "\n";
      }
    }
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Memory allocation failed\n";
    return 1;
  }
  catch (...)
  {
    std::cerr << "Unknown error\n";
    return 2;
  }
  return 0;
}

size_t mansurov::calculateNegativePositive()
{
  size_t count = 0;
  while (std::cin)
  {
    size_t sequenceSize;
    if (!(std::cin >> sequenceSize))
    {
      if (std::cin.eof())
      {
        break;
      }
      std::cerr << "Failed to read number\n";
      return 0;
    }

    for (size_t i = 0; i < sequenceSize; ++i)
    {
      int element;
      if (!(std::cin >> element))
      {
        std::cerr << "Failed to read element\n";
        return 0;
      }
      ++count;
    }
  }
  return count;
}

void mansurov::calculateNegativePositive(size_t& negativeCount, size_t& positiveCount, bool& hasAnyElement)
{
  negativeCount = 0;
  positiveCount = 0;
  hasAnyElement = false;

  while (std::cin)
  {
    size_t sequenceSize;
    if (!(std::cin >> sequenceSize))
    {
      if (std::cin.eof())
      {
        break;
      }
      std::cerr << "Failed to read number\n";
      negativeCount = 0;
      positiveCount = 0;
      return;
    }

    for (size_t i = 0; i < sequenceSize; ++i)
    {
      int element;
      if (!(std::cin >> element))
      {
        std::cerr << "Failed to read element\n";
        negativeCount = 0;
        positiveCount = 0;
        return;
      }

      hasAnyElement = true;

      if (element < 0)
      {
        ++negativeCount;
      }
      else if (element > 0)
      {
        ++positiveCount;
      }
    }
  }
}