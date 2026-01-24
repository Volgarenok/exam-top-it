#include <iostream>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <istream>

namespace smirnova
{
  struct Sequence
  {
    int* data;
    int size;
    int capacity;

    Sequence()
      : data(nullptr),
        size(0),
        capacity(0)
    {
    }

    ~Sequence()
    {
      delete[] data;
    }
  };

  struct SequenceCollection
  {
    Sequence* sequences;
    int count;
    int capacity;
    int totalElements;

    SequenceCollection()
      : sequences(nullptr),
        count(0),
        capacity(0),
        totalElements(0)
    {
    }

    ~SequenceCollection()
    {
      for (int i = 0; i < count; ++i)
      {
        delete[] sequences[i].data;
      }
      delete[] sequences;
    }
  };

  bool addToSequence(
  Sequence* seq,
  int value)
{
  if (seq->size >= seq->capacity)
  {
    int newCapacity;
    if (seq->capacity == 0)
    {
      newCapacity = 4;
    }
    else
    {
      newCapacity = seq->capacity * 2;
    }
    int* newData = new int[newCapacity];
    if (newData == nullptr)
    {
      return false;
    }

    // Копируем существующие данные
    for (int i = 0; i < seq->size; ++i)
    {
      newData[i] = seq->data[i];
    }

    delete[] seq->data;
    seq->data = newData;
    seq->capacity = newCapacity;
  }

  seq->data[seq->size++] = value;
  return true;
}

bool addSequenceToCollection(
  SequenceCollection* col,
  Sequence* seq)
{
  if (col->count >= col->capacity)
  {
    int newCapacity;
    if (col->capacity == 0)
    {
      newCapacity = 4;
    }
    else
    {
      newCapacity = col->capacity * 2;
    }
    Sequence* newSeqs = new Sequence[newCapacity];
    if (newSeqs == nullptr)
    {
      return false;
    }

    // Копируем существующие последовательности
    for (int i = 0; i < col->count; ++i)
    {
      if (col->sequences[i].size > 0)
      {
        newSeqs[i].data = new int[col->sequences[i].size];
        if (newSeqs[i].data == nullptr)
        {
          // Освобождаем уже выделенную память
          for (int j = 0; j < i; ++j)
          {
            delete[] newSeqs[j].data;
          }
          delete[] newSeqs;
          return false;
        }
        
        for (int j = 0; j < col->sequences[i].size; ++j)
        {
          newSeqs[i].data[j] = col->sequences[i].data[j];
        }
        newSeqs[i].size = col->sequences[i].size;
        newSeqs[i].capacity = col->sequences[i].size;
      }
      else
      {
        newSeqs[i].data = nullptr;
        newSeqs[i].size = 0;
        newSeqs[i].capacity = 0;
      }
    }

    // Освобождаем старый массив
    for (int i = 0; i < col->count; ++i)
    {
      delete[] col->sequences[i].data;
    }
    delete[] col->sequences;
    
    col->sequences = newSeqs;
    col->capacity = newCapacity;
  }

  // Копируем данные новой последовательности
  col->sequences[col->count].data = new int[seq->size];
  if (col->sequences[col->count].data == nullptr)
  {
    return false;
  }

  for (int i = 0; i < seq->size; ++i)
  {
    col->sequences[col->count].data[i] = seq->data[i];
  }

  col->sequences[col->count].size = seq->size;
  col->sequences[col->count].capacity = seq->size;
  col->totalElements += seq->size;
  col->count++;

  return true;
}

  void calculateSize(
    const SequenceCollection* col)
  {
    std::cout << col->totalElements << std::endl;
  }

  void calculateMaxln(
    const SequenceCollection* col)
  {
    int maxSize = 0;
    for (int i = 0; i < col->count; ++i)
    {
      if (col->sequences[i].size > maxSize)
      {
        maxSize = col->sequences[i].size;
      }
    }
    std::cout << maxSize << std::endl;
  }

  void calculateNegative(
    const SequenceCollection* col)
  {
    int count = 0;
    for (int i = 0; i < col->count; ++i)
    {
      for (int j = 0; j < col->sequences[i].size; ++j)
      {
        if (col->sequences[i].data[j] < 0)
        {
          count++;
        }
      }
    }
    std::cout << count << std::endl;
  }

  bool isInteger(
    const char* str)
  {
    if (str == nullptr || *str == '\0')
    {
      return false;
    }

    const char* p = str;

    if (*p == '+' || *p == '-')
    {
      p++;
    }

    if (*p == '\0')
    {
      return false;
    }

    while (*p != '\0')
    {
      if (*p < '0' || *p > '9')
      {
        return false;
      }
      p++;
    }

    return true;
  }

  bool safeStrtol(
    const char* str,
    int& result)
  {
    if (!isInteger(str))
    {
      return false;
    }

    char* endptr;
    long val = std::strtol(str, &endptr, 10);

    if (*endptr != '\0')
    {
      return false;
    }

    if (val < INT_MIN || val > INT_MAX)
    {
      return false;
    }

    result = static_cast<int>(val);
    return true;
  }

  int readInput(
    SequenceCollection* col)
  {
    char buffer[256];
    int seqSize;
    bool hasElements = false;
    bool inputEmpty = true;

    while (std::cin >> buffer)
    {
      inputEmpty = false;
      int value;
      if (!safeStrtol(buffer, value))
      {
        std::cerr << "Invalid number format" << std::endl;
        return 2;
      }

      if (seqSize < 0)
      {
        std::cerr << "Sequence size cannot be negative" << std::endl;
        return 2;
      }

      Sequence seq;

      for (int i = 0; i < seqSize; ++i)
      {
        if (!(std::cin >> buffer))
        {
          std::cerr << "Unexpected end of input" << std::endl;
          return 7;
        }

        int value;
        if (!safeStrtol(buffer, value))
        {
          std::cerr << "Invalid number format" << std::endl;
          return 2;
        }

        if (!addToSequence(&seq, value))
        {
          std::cerr << "Memory allocation failed" << std::endl;
          return 1;
        }
        hasElements = true;
      }

      if (!addSequenceToCollection(col, &seq))
      {
        std::cerr << "Memory allocation failed" << std::endl;
        return 1;
      }
    }

    if (inputEmpty)
    {
      std::cerr << "Empty input" << std::endl;
      return 6;
    }

    if (!hasElements)
    {
      std::cerr << "No elements found" << std::endl;
      return 3;
    }

    return 0;
  }
}

int readInput(
  SequenceCollection* col)
{
  char buffer[256];
  int seqSize;
  bool hasElements = false;
  bool inputEmpty = true;

  while (std::cin >> buffer)
  {
    inputEmpty = false;

    if (!safeStrtol(buffer, seqSize))
    {
      std::cerr << "Invalid number format" << std::endl;
      return 2;
    }

    if (seqSize < 0)
    {
      std::cerr << "Sequence size cannot be negative" << std::endl;
      return 2;
    }

    Sequence seq;

    for (int i = 0; i < seqSize; ++i)
    {
      if (!(std::cin >> buffer))
      {
        std::cerr << "Unexpected end of input" << std::endl;
        return 7;
      }

      int value;
      if (!safeStrtol(buffer, value))
      {
        std::cerr << "Invalid number format" << std::endl;
        return 2;
      }

      if (!addToSequence(&seq, value))
      {
        std::cerr << "Memory allocation failed" << std::endl;
        return 1;
      }
      hasElements = true;
    }

    if (!addSequenceToCollection(col, &seq))
    {
      std::cerr << "Memory allocation failed" << std::endl;
      return 1;
    }
  }

  if (inputEmpty)
  {
    std::cerr << "Empty input" << std::endl;
    return 6;
  }

  if (!hasElements)
  {
    std::cerr << "No elements found" << std::endl;
    return 3;
  }

  return 0;
}
