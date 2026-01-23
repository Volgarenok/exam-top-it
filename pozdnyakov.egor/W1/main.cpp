#include <iostream>
#include <new>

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

void runTrait(const DataStore& store, const char* trait)
{
  if (isEqual(trait, "size"))
  {
    long long totalSize = 0;
    for (int i = 0; i < store.count; ++i)
    {
      totalSize += store.sequences[i].length;
    }
    std::cout << totalSize << std::endl;
  }
  else if (isEqual(trait, "sum-positive"))
  {
    long long sum = 0;
    for (int i = 0; i < store.count; ++i)
    {
      for (int j = 0; j < store.sequences[i].length; ++j)
      {
        if (store.sequences[i].elements[j] > 0)
        {
          sum += store.sequences[i].elements[j];
        }
      }
    }
    std::cout << sum << std::endl;
  }
  else if (isEqual(trait, "minln"))
  {
    if (store.count == 0)
    {
      std::cout << 0 << std::endl;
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
      std::cout << minLen << std::endl;
    }
  }
  else
  {
    std::cout << "<NOT SUPPORT>" << std::endl;
    exit(5);
  }
}

int main(int argc, char* argv[])
{
  if (argc != 2)
  {
    return 4;
  }

  DataStore store;
  init(store);

  bool anyInput = false;
  int length;

  while (std::cin >> length)
  {
    anyInput = true;

    int* tempArr = new(std::nothrow) int[length];

    if (!tempArr)
    {
      clear(store);
      return 1;
    }

    for (int i = 0; i < length; ++i)
    {
      if (!(std::cin >> tempArr[i]))
      {
        delete[] tempArr;
        clear(store);

        if (std::cin.eof())
        {
          return 7;
        }
        else
        {
          return 2;
        }
      }
    }

    if (!addSequence(store, length, tempArr))
    {
      delete[] tempArr;
      clear(store);
      return 1;
    }

    delete[] tempArr;
  }

  if (!std::cin.eof())
  {
    clear(store);
    return 2;
  }

  if (!anyInput)
  {
    clear(store);
    return 6;
  }

  runTrait(store, argv[1]);

  clear(store);
  return 0;
}
