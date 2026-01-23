#ifndef KUZNETSOV_PETR_ALLMETHODS_HPP
#define KUZNETSOV_PETR_ALLMETHODS_HPP
#include <cstddef>
#include <iosfwd>

namespace kuznetsov {
  void append(int*** array, int** element, size_t capacity);
  void append(size_t** array, size_t element, size_t capacity);
  void deleting(int** array, size_t count);
  int match(const char* const* commands, const char* enter, size_t count);

  void size(const int* const* seqs, const size_t* lens, size_t count, std::ostream& out);
  void median(const int* const* seqs, const size_t* lens, size_t count, std::ostream& out);
  void maxln(const int* const* seqs, const size_t* lens, size_t count, std::ostream& out);
  void maxseq(const int* const* seqs, const size_t* lens, size_t count, std::ostream& out);
  void minln(const int* const* seqs, const size_t* lens, size_t count, std::ostream& out);
  void minseq(const int* const* seqs, const size_t* lens, size_t count, std::ostream& out);
  void negative(const int* const* seqs, const size_t* lens, size_t count, std::ostream& out);
  void positive(const int* const* seqs, const size_t* lens, size_t count, std::ostream& out);
  void medianln(const int* const* seqs, const size_t* lens, size_t count, std::ostream& out);
  void empty(const int* const* seqs, const size_t* lens, size_t count, std::ostream& out);
  void sumNegative(const int* const* seqs, const size_t* lens, size_t count, std::ostream& out);
  void sumPositive(const int* const* seqs, const size_t* lens, size_t count, std::ostream& out);
  void average(const int* const* seqs, const size_t* lens, size_t count, std::ostream& out);
  void sigma(const int* const* seqs, const size_t* lens, size_t count, std::ostream& out);
  void dobsov(const int* const* seqs, const size_t* lens, size_t count, std::ostream& out);

  int cmpInt(const void* a, const void* b);
  int cmpSize(const void* a, const void* b);
}
#endif

