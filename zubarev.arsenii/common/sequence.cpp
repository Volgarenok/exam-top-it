#include "sequence.hpp"
#include <algorithm> 

namespace zubarev {
  void freeSequences(Sequence* seqs, size_t count)
  {
    for (size_t i = 0; i < count; ++i) {
      delete[] seqs[i].data;
    }
    delete[] seqs;
  }

  size_t calcSize(const Sequence* seqs, size_t seqCount)
  {
    size_t count = 0;
    for (size_t i = 0; i < seqCount; ++i) {
      count += seqs[i].size;
    }
    return count;
  }

  size_t countPositive(const Sequence* seqs, size_t seqCount)
  {
    size_t countOfPos = 0;
    for (size_t i = 0; i < seqCount; ++i) {
      for (size_t j = 0; j < seqs[i].size; ++j) {
        if (seqs[i].data[j] > 0) {
          countOfPos++;
        }
      }
    }
    return countOfPos;
  }

  size_t calcMaxLen(const Sequence* seqs, size_t seqCount)
  {
    if (seqCount == 0)
      return 0;
    size_t maxlen = seqs[0].size;
    for (size_t i = 1; i < seqCount; ++i) {
      maxlen = std::max(maxlen, seqs[i].size);
    }
    return maxlen;
  }

  size_t countEmpty(const Sequence* seqs, size_t seqCount)
  {
    size_t countOfEm = 0;
    for (size_t i = 0; i < seqCount; ++i) {
      if (seqs[i].size == 0) {
        countOfEm++;
      }
    }
    return countOfEm;
  }

}
