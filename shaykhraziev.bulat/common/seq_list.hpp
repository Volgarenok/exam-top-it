#ifndef SHAYKHRAZIEV_SEQ_LIST_HPP
#define SHAYKHRAZIEV_SEQ_LIST_HPP

#include <cstddef>
#include "sequence.hpp"

namespace shaykhraziev
{

  struct SeqList
  {
    Sequence* a;
    size_t n;
    size_t cap;

    SeqList();
    bool reserve(size_t new_cap);
    bool push(const Sequence& s);
    ~SeqList();
  };

}

#endif

