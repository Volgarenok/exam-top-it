  #include <iostream>
  #include <cstring>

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
        for (int i = 0; i < data->count; i++)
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
  }

  int main()
  {
    Data* data = createData();
    std::cout << "size: " << size(data) << "\n";
    std::cout << "negatives: " << negative(data) << "\n";
    std::cout << "positives: " << positive(data) << "\n";
    freeData(data);
    return 0;
  }
