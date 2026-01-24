#include "utils.hpp"
#include <iostream>
#include <cmath>
#include <cstring>
#include <iomanip>
#include <new>

void shaykhraziev::write_err(const char* msg)
{
  std::cerr << msg << "\n";
}

void shaykhraziev::sort_ints(int* a, size_t n)
{
  for (size_t i = 1; i < n; ++i) {
    int key = a[i];
    size_t j = i;

    while (j > 0 && a[j - 1] > key) {
      a[j] = a[j - 1];
      --j;
    }

    a[j] = key;
  }
}

void shaykhraziev::sort_size_t(size_t* a, size_t n)
{
  for (size_t i = 1; i < n; ++i) {
    size_t key = a[i];
    size_t j = i;

    while (j > 0 && a[j - 1] > key) {
      a[j] = a[j - 1];
      --j;
    }

    a[j] = key;
  }
}

void shaykhraziev::print_double_clean(double x)
{
  double rx = std::round(x);
  if (std::fabs(x - rx) < 1e-12) {
    std::cout << static_cast<long long>(rx) << "\n";
  } else {
    std::cout << std::setprecision(15) << x << "\n";
  }
}

void shaykhraziev::print_seq(const Sequence* s)
{
  if (!s) {
    std::cout << "0\n";
    return;
  }

  std::cout << s->len;
  for (size_t i = 0; i < s->len; ++i) {
    std::cout << " " << s->data[i];
  }
  std::cout << "\n";
}

double shaykhraziev::median_of_ints(const int* a, size_t n)
{
  if (n == 0) {
    return 0.0;
  }

  if (n % 2 == 1) {
    return static_cast<double>(a[n / 2]);
  }

  size_t i = n / 2 - 1;
  size_t j = n / 2;
  return (static_cast<double>(a[i]) + static_cast<double>(a[j])) / 2.0;
}

double shaykhraziev::median_of_lengths(const SeqList& seqs)
{
  size_t m = seqs.n;
  if (m == 0) {
    return 0.0;
  }

  size_t* lens = nullptr;
  try {
    lens = new size_t[m];
  } catch (const std::bad_alloc&) {
    return std::nan("");
  }

  for (size_t i = 0; i < m; ++i) {
    lens[i] = seqs.a[i].len;
  }

  sort_size_t(lens, m);

  double res = 0.0;
  if (m % 2 == 1) {
    res = static_cast<double>(lens[m / 2]);
  } else {
    res = (static_cast<double>(lens[m / 2 - 1])
      + static_cast<double>(lens[m / 2])) / 2.0;
  }

  delete[] lens;
  return res;
}

double shaykhraziev::compute_sigma(const IntList& all_elems, double mean)
{
  if (all_elems.n == 0) {
    return 0.0;
  }

  long double acc = 0.0L;
  for (size_t i = 0; i < all_elems.n; ++i) {
    long double d =
      static_cast<long double>(all_elems.a[i]) - static_cast<long double>(mean);
    acc += d * d;
  }

  long double var = acc / static_cast<long double>(all_elems.n);
  return std::sqrt(static_cast<double>(var));
}

bool shaykhraziev::trait_in_list(const char* t)
{
  const char* list[] = {
    "size",
    "median",
    "maxln",
    "maxseq",
    "minln",
    "minseq",
    "negative",
    "positive",
    "medianln",
    "empty",
    "sum-negative",
    "sum-positive",
    "average",
    "sigma",
    "dobsov",
    "all"
  };

  for (size_t i = 0; i < sizeof(list) / sizeof(list[0]); ++i) {
    if (std::strcmp(t, list[i]) == 0) {
      return true;
    }
  }

  return false;
}
