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
