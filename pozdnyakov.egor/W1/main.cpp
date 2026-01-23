#include <iostream>
#include <cstring>
#include <new>

struct Sequence {
  int* elements;
  int length;
};

struct DataStore {
  Sequence* sequences;
  int count;
  int capacity;
};
