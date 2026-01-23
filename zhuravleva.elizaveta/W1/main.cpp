  #include <iostream>
  #include <cstring>
  #include <string>

namespace zhuravleva
{
  struct Data
  {
    int* numbers;
    size_t count;
    size_t capacity;
  };
   size_t size(Data* data)
  {
    return data -> count;
  }

  size_t negative(Data* data)
  {
    size_t count = 0;
    for (size_t i = 0; i < data -> count; i++)
    {
      if (data->numbers[i] < 0)
      {
        count++;
      }
    }
    return count;
  }

  size_t positive(Data* data)
  {
    size_t count = 0;
    for (size_t i = 0; i < data->count; i++)
    {
      if (data->numbers[i] > 0)
      {
        count++;
      }
    }
    return count;
  }

  Data* createData()
  {
    Data* data = new Data;
    data->capacity = 10;
    data->count = 0;
    data->numbers = new int[data->capacity];
    return data;
  }

  void freeData(Data* data)
  {
    delete[] data->numbers;
    delete data;
  }

  bool addNumber(Data* data, int value)
  {
    if (data->count == data->capacity)
    {
      int newCapacity = data->capacity * 2;
      int* newArray = new int[newCapacity];
      if (!newArray) return false;
      for (size_t i = 0; i < data->count; i++)
      {
        newArray[i] = data->numbers[i];
      }
      delete[] data->numbers;
      data->numbers = newArray;
      data->capacity = newCapacity;
    }
    data->numbers[data->count] = value;
    data->count++;
    return true;
  }

  int readData(Data* data, bool& hasElements, bool& incompleteSequence)
  {
    int seqSize;
    hasElements = false;
    incompleteSequence = false;
    while (std::cin >> seqSize)
    {
      if (seqSize < 0)
      {
        return 2;
      }
      for (int i = 0; i < seqSize; i++)
      {
        int element;
        if (!(std::cin >> element))
        {
          if (std::cin.eof())
          {
            incompleteSequence = true;
            return 7;
          }
          return 2;
        }
        hasElements = true;
        if (!addNumber(data, element))
        {
          return 1;
        }
      }
    }
    return 0;
  }

  bool stringsEqual(const char* str1, const char* str2)
  {
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0')
    {
      if (str1[i] != str2[i])
      {
        return false;
      }
      i++;
    }
    return str1[i] == str2[i];
  }
}

int main(int argc, char* argv[])
{
  if (argc != 2)
  {
    std::cerr << "Incorrect command line arguments\n";
    return 4;
  }

  if (!zhuravleva::stringsEqual(argv[1], "size") &&
      !zhuravleva::stringsEqual(argv[1], "negative") &&
      !zhuravleva::stringsEqual(argv[1], "positive"))
  {
    std::cerr << "<NOT SUPPORT>\n";
    return 5;
  }

  if (std::cin.eof())
  {
    std::cerr << "Empty input\n";
    return 6;
  }
  zhuravleva::Data* data = zhuravleva::createData();
  if (!data || !data->numbers)
  {
    std::cerr << "Memory allocation failed\n";
    return 1;
  }
  bool hasElements = false;
  bool incompleteSequence = false;
  int result = zhuravleva::readData(data, hasElements, incompleteSequence);
  if (result == 1)
  {
    std::cerr << "Memory allocation failed while reading\n";
    zhuravleva::freeData(data);
    return 1;
  }
  else if (result == 2)
  {
    std::cerr << "Reading error\n";
    zhuravleva::freeData(data);
    return 2;
  }
  else if (result == 7)
  {
    std::cerr << "Not enough elements\n";
    zhuravleva::freeData(data);
    return 7;
  }
  if (!std::cin.eof() && std::cin.fail())
  {
    std::cerr << "Reading error\n";
    zhuravleva::freeData(data);
    return 2;
  }
  if (hasElements == false)
  {
    std::cerr << "Line is empty\n";
    zhuravleva::freeData(data);
    return 3;
  }

  if (zhuravleva::stringsEqual(argv[1], "size"))
  {
    std::cout << zhuravleva::size(data) << "\n";
  }
  else if (zhuravleva::stringsEqual(argv[1], "negative"))
  {
    std::cout << zhuravleva::negative(data) << "\n";
  }
  else if (zhuravleva::stringsEqual(argv[1], "positive"))
  {
    std::cout << zhuravleva::positive(data) << "\n";
  }
  zhuravleva::freeData(data);
  return 0;
}
