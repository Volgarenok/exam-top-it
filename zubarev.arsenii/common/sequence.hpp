#ifndef SEQUENCE_H
#define SEQUENCE_H

#include <iostream>
#include <cstddef>
#include <cstring>
#include <algorithm>

namespace zubarev {

  struct Sequence {
      int* data;
      size_t size;
  };

  void freeSequences(Sequence* seqs, size_t count);
  size_t calcSize(const Sequence* seqs, size_t seqCount);
  size_t countPositive(const Sequence* seqs, size_t seqCount);
  size_t calcMaxLen(const Sequence* seqs, size_t seqCount);
  size_t countEmpty(const Sequence* seqs, size_t seqCount);

}
#endif
