#include <iostream>
#include <new>
#include <cmath>
#include <cstring>
#include <iomanip>
#include <cstdint>

namespace shaykhraziev
{

  struct Sequence
  {
    int* data;
    size_t len;
    long long sum;
  };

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

  struct IntList
  {
    int* a;
    size_t n;
    size_t cap;

    IntList();
    bool reserve(size_t new_cap);
    bool push(int x);
    ~IntList();
  };

  void write_err(const char* msg);
  void sort_ints(int* a, size_t n);
  void sort_size_t(size_t* a, size_t n);
  void print_double_clean(double x);
  void print_seq(const Sequence* s);

  struct Stats
  {
    size_t total_elems = 0;
    size_t neg_cnt = 0;
    size_t pos_cnt = 0;
    size_t empty_cnt = 0;
    size_t max_len = 0;
    size_t min_len = 0;
    bool has_len = false;

    long long sum_neg = 0;
    long long sum_pos = 0;
    long long sum_all = 0;

    double mean = 0.0;
    double sigma = 0.0;
    size_t dobsov = 0;

    const Sequence* max_seq = nullptr;
    const Sequence* min_seq = nullptr;
  };

  double median_of_ints(const int* a, size_t n);
  double median_of_lengths(const SeqList& seqs);
  double compute_sigma(const IntList& all_elems, double mean);
  bool trait_in_list(const char* t);

}

shaykhraziev::SeqList::SeqList():
  a(nullptr),
  n(0),
  cap(0)
{
}

bool shaykhraziev::SeqList::reserve(size_t new_cap)
{
  if (new_cap <= cap) {
    return true;
  }

  Sequence* b = nullptr;
  try {
    b = new Sequence[new_cap];
  } catch (const std::bad_alloc&) {
    return false;
  }

  for (size_t i = 0; i < n; ++i) {
    b[i] = a[i];
  }

  delete[] a;
  a = b;
  cap = new_cap;
  return true;
}

bool shaykhraziev::SeqList::push(const Sequence& s)
{
  if (n == cap) {
    size_t nc = 0;
    if (cap == 0) {
      nc = 8u;
    } else {
      nc = cap * 2u;
    }

    if (!reserve(nc)) {
      return false;
    }
  }

  a[n] = s;
  ++n;
  return true;
}

shaykhraziev::SeqList::~SeqList()
{
  for (size_t i = 0; i < n; ++i) {
    delete[] a[i].data;
  }
  delete[] a;
}

shaykhraziev::IntList::IntList():
  a(nullptr),
  n(0),
  cap(0)
{
}

bool shaykhraziev::IntList::reserve(size_t new_cap)
{
  if (new_cap <= cap) {
    return true;
  }

  int* b = nullptr;
  try {
    b = new int[new_cap];
  } catch (const std::bad_alloc&) {
    return false;
  }

  for (size_t i = 0; i < n; ++i) {
    b[i] = a[i];
  }

  delete[] a;
  a = b;
  cap = new_cap;
  return true;
}

bool shaykhraziev::IntList::push(int x)
{
  if (n == cap) {
    size_t nc = 0;
    if (cap == 0) {
      nc = 16u;
    } else {
      nc = cap * 2u;
    }

    if (!reserve(nc)) {
      return false;
    }
  }

  a[n] = x;
  ++n;
  return true;
}

shaykhraziev::IntList::~IntList()
{
  delete[] a;
}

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

int main(int argc, char** argv)
{
  if (argc != 2) {
    std::cerr << "bad args\n";
    return 4;
  }

}
