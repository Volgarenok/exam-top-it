#include <iostream>
#include <cstdlib>
#include <cstring>

namespace smirnova
{
  struct Sequence 
  {
    int* data;
    int size;
    int capacity;
    
    Sequence():
    data(nullptr),
    size(0),
    capacity(0) {}
    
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
    int total_elements;
    
    SequenceCollection(): 
    sequences(nullptr),
    count(0),
    capacity(0),
    total_elements(0) {}
    
    ~SequenceCollection() 
    {
      for (int i = 0; i < count; i++)
      {
        delete[] sequences[i].data;
      }
      delete[] sequences;
    }
  };
}