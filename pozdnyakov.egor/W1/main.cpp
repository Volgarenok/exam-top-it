#include <iostream>
#include <new>

namespace pozdnyakov
{
  struct Sequence
  {
    int* elements;
    int length;
  };

  struct DataStore
  {
    Sequence* sequences;
    int count;
    int capacity;
  };

  bool isEqual(const char* s1, const char* s2)
  {
    while (*s1 && *s2)
    {
      if (*s1 != *s2)
      {
        return false;
      }
      s1++;
      s2++;
    }

    if (*s1 == '\0' && *s2 == '\0')
    {
      return true;
    }
    else
    {
      return false;
    }
  }

  void init(DataStore& store)
  {
    store.sequences = nullptr;
    store.count = 0;
    store.capacity = 0;
  }

  void clear(DataStore& store)
  {
    for (int i = 0; i < store.count; ++i)
    {
      delete[] store.sequences[i].elements;
    }
    delete[] store.sequences;
    store.sequences = nullptr;
    store.count = 0;
    store.capacity = 0;
  }

  bool addSequence(DataStore& store, int length, int* tempArray)
  {
    if (store.count == store.capacity)
    {
      int newCapacity;
      if (store.capacity == 0)
      {
        newCapacity = 1;
      }
      else
      {
        newCapacity = store.capacity * 2;
      }

      Sequence* newSeqArray = new(std::nothrow) Sequence[newCapacity];

      if (!newSeqArray)
      {
        return false;
      }

      for (int i = 0; i < store.count; ++i)
      {
        newSeqArray[i] = store.sequences[i];
      }

      delete[] store.sequences;
      store.sequences = newSeqArray;
      store.capacity = newCapacity;
    }

    store.sequences[store.count].length = length;
    store.sequences[store.count].elements = new(std::nothrow) int[length];

    if (!store.sequences[store.count].elements)
    {
      return false;
    }

    for (int i = 0; i < length; ++i)
    {
      store.sequences[store.count].elements[i] = tempArray[i];
    }

    store.count++;
    return true;
  }

  int calculateTrait(const DataStore& store, const char* trait, long long& result)
  {
    if (isEqual(trait, "size"))
    {
      result = 0;
      for (int i = 0; i < store.count; ++i)
      {
        result += store.sequences[i].length;
      }
      return 0;
    }
    else if (isEqual(trait, "sum-positive"))
    {
      result = 0;
      for (int i = 0; i < store.count; ++i)
      {
        for (int j = 0; j < store.sequences[i].length; ++j)
        {
          if (store.sequences[i].elements[j] > 0)
          {
            result += store.sequences[i].elements[j];
          }
        }
      }
      return 0;
    }
    else if (isEqual(trait, "minln"))
    {
      if (store.count == 0)
      {
        result = 0;
      }
      else
      {
        int minLen = store.sequences[0].length;
        for (int i = 1; i < store.count; ++i)
        {
          if (store.sequences[i].length < minLen)
          {
            minLen = store.sequences[i].length;
          }
        }
        result = minLen;
      }
      return 0;
    }
    else
    {
      return 5;
    }
  }
}

int main(int argc, char* argv[])
{
  if (argc != 2)
  {
    std::cerr << "Invalid command line arguments\n";
    return 4;
  }

  pozdnyakov::DataStore store;
  pozdnyakov::init(store);

  bool anyInput = false;
  int length;

  while (std::cin >> length)
  {
    anyInput = true;

    int* tempArr = new(std::nothrow) int[length];

    if (!tempArr)
    {
      std::cerr << "Memory allocation failed\n";
      pozdnyakov::clear(store);
      return 1;
    }

    for (int i = 0; i < length; ++i)
    {
      if (!(std::cin >> tempArr[i]))
      {
        delete[] tempArr;
        pozdnyakov::clear(store);

        if (std::cin.eof())
        {
          std::cerr << "Unexpected end of file\n";
          return 7;
        }
        else
        {
          std::cerr << "Invalid input (not a number)\n";
          return 2;
        }
      }
    }

    if (!pozdnyakov::addSequence(store, length, tempArr))
    {
      std::cerr << "Memory allocation failed during add\n";
      delete[] tempArr;
      pozdnyakov::clear(store);
      return 1;
    }

    delete[] tempArr;
  }

  if (!std::cin.eof())
  {
    std::cerr << "Invalid input (failed to read length)\n";
    pozdnyakov::clear(store);
    return 2;
  }

  if (!anyInput)
  {
    std::cerr << "Input is empty\n";
    pozdnyakov::clear(store);
    return 6;
  }

  long long resultValue = 0;
  int traitStatus = pozdnyakov::calculateTrait(store, argv[1], resultValue);

  if (traitStatus == 0)
  {
    std::cout << resultValue << '\n';
    pozdnyakov::clear(store);
    return 0;
  }
  else
  {
    std::cout << "<NOT SUPPORT>\n";
    std::cerr << "Trait not supported\n";
    pozdnyakov::clear(store);
    return 5;
  }
}
