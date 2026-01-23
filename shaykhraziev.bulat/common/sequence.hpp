#ifndef SHAYKHRAZIEV_SEQUENCE_HPP
#define SHAYKHRAZIEV_SEQUENCE_HPP

#include <cstddef>

namespace shaykhraziev
{

  struct Sequence
  {
    int* data;
    size_t len;
    long long sum;
  };

}

#endif

