#ifndef SHAYKHRAZIEV_INT_LIST_HPP
#define SHAYKHRAZIEV_INT_LIST_HPP

#include <cstddef>

namespace shaykhraziev
{

  struct IntList
  {
    int* a;
    size_t n;
    size_t cap;

    IntList();
    bool reserve(size_t new_cap);
    bool push(int x);
    ~IntList();
  };

}

#endif

