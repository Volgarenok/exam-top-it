#include <iostream>
#include <cstdlib>
#include <cstring>
#include <climits>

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

      std::memcpy(
        newData,
        seq->data,
        seq->size * sizeof(int));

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

      std::memcpy(
        newSeqs,
        col->sequences,
        col->count * sizeof(Sequence));

      delete[] col->sequences;
      col->sequences = newSeqs;
      col->capacity = newCapacity;
    }

    col->sequences[col->count].data = new int[seq->size];
    if (col->sequences[col->count].data == nullptr)
    {
      return false;
    }

    std::memcpy(
      col->sequences[col->count].data,
      seq->data,
      seq->size * sizeof(int));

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
}