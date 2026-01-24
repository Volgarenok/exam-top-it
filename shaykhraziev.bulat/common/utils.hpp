#ifndef SHAYKHRAZIEV_UTILS_HPP
#define SHAYKHRAZIEV_UTILS_HPP

#include <cstddef>
#include "sequence.hpp"
#include "seq_list.hpp"
#include "int_list.hpp"

namespace shaykhraziev
{

  void write_err(const char* msg);
  void sort_ints(int* a, size_t n);
  void sort_size_t(size_t* a, size_t n);
  void print_double_clean(double x);
  void print_seq(const Sequence* s);

  double median_of_ints(const int* a, size_t n);
  double median_of_lengths(const SeqList& seqs);
  double compute_sigma(const IntList& all_elems, double mean);

  bool trait_in_list(const char* t);

}

#endif

