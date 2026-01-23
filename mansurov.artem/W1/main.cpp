#include <iostream>
namespace mansurov
{
    size_t calculateSize();
    void calculateNegativePositive(size_t& negativeCount, size_t& positiveCount, bool& hasAnyElement);
}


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
      // Сохраняем позицию в потоке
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
      // Для negative/positive считаем оба значения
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