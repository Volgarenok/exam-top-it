#include "seqs_array_operations.hpp"

int *khasnulin::makeNums(size_t size)
{
  return new int[size];
}

khasnulin::seq *khasnulin::makeSeq(size_t size)
{
  seq *s = new seq;
  s->size = size;
  try
  {
    s->nums = makeNums(size);
  }
  catch (...)
  {
    delete s;
    throw;
  }
  return s;
}

void khasnulin::clearSeqs(seq **seqs, size_t size)
{
  for (size_t i = 0; i < size; i++)
  {
    delete[] seqs[i]->nums;
    delete seqs[i];
  }
  delete[] seqs;
}

void khasnulin::addSeq(seq ***seqs, size_t oldSize, seq *newSeq)
{
  seq **newSeqs = new seq *[oldSize + 1];
  for (size_t i = 0; i < oldSize; i++)
  {
    newSeqs[i] = (*seqs)[i];
  }
  newSeqs[oldSize] = newSeq;
  delete[] *seqs;
  *seqs = newSeqs;
}
