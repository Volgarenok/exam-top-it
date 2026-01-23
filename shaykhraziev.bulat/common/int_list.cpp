#include "int_list.hpp"
#include <new>

shaykhraziev::IntList::IntList():
  a(nullptr),
  n(0),
  cap(0)
{
}

bool shaykhraziev::IntList::reserve(size_t new_cap)
{
  if (new_cap <= cap) {
    return true;
  }

  int* b = nullptr;
  try {
    b = new int[new_cap];
  } catch (const std::bad_alloc&) {
    return false;
  }

  for (size_t i = 0; i < n; ++i) {
    b[i] = a[i];
  }

  delete[] a;
  a = b;
  cap = new_cap;
  return true;
}

bool shaykhraziev::IntList::push(int x)
{
  if (n == cap) {
    size_t nc = 0;
    if (cap == 0) {
      nc = 16u;
    } else {
      nc = cap * 2u;
    }

    if (!reserve(nc)) {
      return false;
    }
  }

  a[n] = x;
  ++n;
  return true;
}

shaykhraziev::IntList::~IntList()
{
  delete[] a;
}

