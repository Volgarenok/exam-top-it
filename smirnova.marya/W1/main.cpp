#include <iostream>
#include <cstdlib>
#include <cstring>
#include <climits>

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