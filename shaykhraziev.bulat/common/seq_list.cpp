#include "seq_list.hpp"
#include <new>

shaykhraziev::SeqList::SeqList():
  a(nullptr),
  n(0),
  cap(0)
{
}

bool shaykhraziev::SeqList::reserve(size_t new_cap)
{
  if (new_cap <= cap) {
    return true;
  }

  Sequence* b = nullptr;
  try {
    b = new Sequence[new_cap];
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

bool shaykhraziev::SeqList::push(const Sequence& s)
{
  if (n == cap) {
    size_t nc = 0;
    if (cap == 0) {
      nc = 8u;
    } else {
      nc = cap * 2u;
    }

    if (!reserve(nc)) {
      return false;
    }
  }

  a[n] = s;
  ++n;
  return true;
}

shaykhraziev::SeqList::~SeqList()
{
  for (size_t i = 0; i < n; ++i) {
    delete[] a[i].data;
  }
  delete[] a;
}

