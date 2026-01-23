#include <iostream>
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

bool isEqual(const char* s1, const char* s2) {
  while (*s1 && *s2) {
    if (*s1 != *s2) return false;
    s1++;
    s2++;
  }

  return (*s1 == '\0' && *s2 == '\0');
}

void init(DataStore& store) {
  store.sequences = nullptr;
  store.count = 0;
  store.capacity = 0;
}

void clear(DataStore& store) {
  for (int i = 0; i < store.count; ++i) {
    delete[] store.sequences[i].elements;
  }
  delete[] store.sequences;
  store.sequences = nullptr;
  store.count = 0;
  store.capacity = 0;
}
