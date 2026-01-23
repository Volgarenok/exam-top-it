#ifndef FUNCS_HPP
#define FUNCS_HPP

#include "seq.hpp"
#include <iosfwd>

namespace khasnulin
{
  using func = void (*)(std::ostream &out, seq **seqs, size_t size);

  void size(std::ostream &out, seq **seqs, size_t size);
  void median(std::ostream &out, seq **seqs, size_t size);
  void maxseq(std::ostream &out, seq **seqs, size_t size);
  void maxln(std::ostream &out, seq **seqs, size_t size);
  void minln(std::ostream &out, seq **seqs, size_t size);
  void minseq(std::ostream &out, seq **seqs, size_t size);
  void negative(std::ostream &out, seq **seqs, size_t size);
  void positive(std::ostream &out, seq **seqs, size_t size);
  void medianln(std::ostream &out, seq **seqs, size_t size);
  void empty(std::ostream &out, seq **seqs, size_t size);

  void sum_negative(std::ostream &out, seq **seqs, size_t size);
  void sum_positive(std::ostream &out, seq **seqs, size_t size);
  void average(std::ostream &out, seq **seqs, size_t size);
  void dobsov(std::ostream &out, seq **seqs, size_t size);
}

#endif
