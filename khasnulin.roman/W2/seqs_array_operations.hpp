
#ifndef SEQS_ARRAY_OPERATIONS_HPP
#define SEQS_ARRAY_OPERATIONS_HPP

#include "seq.hpp"
#include <iosfwd>

namespace khasnulin
{
  int *makeNums(size_t size);
  seq *makeSeq(size_t size);
  void clearSeqs(seq **seqs, size_t size);

  void addSeq(seq ***seqs, size_t oldSize, seq *newSeq);
}

#endif
