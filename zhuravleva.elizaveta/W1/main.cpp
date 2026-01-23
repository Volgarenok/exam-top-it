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
