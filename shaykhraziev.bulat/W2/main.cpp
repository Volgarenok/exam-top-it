#include <iostream>
#include <fstream>
#include <new>
#include <cmath>
#include <cstring>
#include <iomanip>
#include <cstdint>
#include <limits>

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

  void write_err(const char* msg);

  void sort_ints(int* a, size_t n);
  void sort_size_t(size_t* a, size_t n);

  void print_double_clean(double x);
  void print_seq(const Sequence* s);

  double median_of_ints(const int* a, size_t n);
  double median_of_lengths(const SeqList& seqs);
  double compute_sigma(const IntList& all_elems, double mean);

  bool trait_in_list(const char* t);

  int parse_one_stream(
    std::istream& in,
    std::ostream& out,
    SeqList& seqs,
    IntList& all_elems,
    Stats& st,
    bool& saw_any_token
  );

  int parse_all_files(
    char** argv,
    int argc,
    std::ostream& out,
    SeqList& seqs,
    IntList& all_elems,
    Stats& st
  );

  int run(int argc, char** argv);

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

int shaykhraziev::parse_one_stream(
  std::istream& in,
  std::ostream& out,
  SeqList& seqs,
  IntList& all_elems,
  Stats& st,
  bool& saw_any_token
)
{
  long long nll = 0;
  while (true) {
    if (!(in >> nll)) {
      if (in.eof()) {
        return 0;
      }
      return 2;
    }

    saw_any_token = true;

    if (nll < 0) {
      return 2;
    }
    if (static_cast<unsigned long long>(nll)
      > static_cast<unsigned long long>(std::numeric_limits<size_t>::max())) {
      return 2;
    }

    size_t n = static_cast<size_t>(nll);

    Sequence s;
    s.len = n;
    s.sum = 0;
    s.data = nullptr;

    if (n == 0) {
      ++st.empty_cnt;
    } else {
      try {
        s.data = new int[n];
      } catch (const std::bad_alloc&) {
        return 1;
      }
    }

    for (size_t i = 0; i < n; ++i) {
      long long xll = 0;
      if (!(in >> xll)) {
        if (in.eof()) {
          return 13;
        }
        return 2;
      }
      if (xll < INT32_MIN || xll > INT32_MAX) {
        return 2;
      }

      int x = static_cast<int>(xll);
      s.data[i] = x;
      s.sum += x;

      if (!all_elems.push(x)) {
        return 1;
      }

      ++st.total_elems;
      st.sum_all += x;

      if (x < 0) {
        ++st.neg_cnt;
        st.sum_neg += x;
      }
      if (x > 0) {
        ++st.pos_cnt;
        st.sum_pos += x;
      }
    }

    if (s.sum < 61) {
      ++st.dobsov;
    }

    if (!st.has_len) {
      st.has_len = true;
      st.max_len = s.len;
      st.min_len = s.len;
    } else {
      if (s.len > st.max_len) {
        st.max_len = s.len;
        st.max_seq = nullptr;
      }
      if (s.len < st.min_len) {
        st.min_len = s.len;
        st.min_seq = nullptr;
      }
    }

    if (!seqs.push(s)) {
      return 1;
    }

    if (st.max_seq == nullptr && s.len == st.max_len) {
      st.max_seq = &seqs.a[seqs.n - 1];
    }
    if (st.min_seq == nullptr && s.len == st.min_len) {
      st.min_seq = &seqs.a[seqs.n - 1];
    }
    if (s.len == st.max_len) {
      st.max_seq = &seqs.a[seqs.n - 1];
    }
    if (s.len == st.min_len) {
      st.min_seq = &seqs.a[seqs.n - 1];
    }

    out << s.len;
    for (size_t i = 0; i < s.len; ++i) {
      out << " " << s.data[i];
    }
    out << "\n";
  }
}

int shaykhraziev::parse_all_files(
  char** argv,
  int argc,
  std::ostream& out,
  SeqList& seqs,
  IntList& all_elems,
  Stats& st
)
{
  bool has_file_with_no_tokens = false;
  for (size_t i = 3; i < argc; ++i) {
    std::ifstream in(argv[i]);
    if (!in) {
      return 11;
    }

    bool saw_any_token = false;
    int r = parse_one_stream(in, out, seqs, all_elems, st, saw_any_token);
    if (r != 0) {
      return r;
    }

    has_file_with_no_tokens = has_file_with_no_tokens || !saw_any_token;
  }

  if (st.total_elems == 0) {
    return 3;
  }

  if (has_file_with_no_tokens) {
    return 12;
  }

  return 0;
}

int shaykhraziev::run(int argc, char** argv)
{
  if (argc < 4) {
    write_err("bad args");
    return 4;
  }

  const char* trait = argv[1];
  if (!trait_in_list(trait)) {
    write_err("trait is not in list");
    return 5;
  }

  const char* out_name = argv[2];
  std::ofstream out(out_name);
  if (!out) {
    write_err("cannot open output");
    return 11;
  }

  SeqList seqs;
  IntList all_elems;
  Stats st;

  int pr = parse_all_files(argv, argc, out, seqs, all_elems, st);
  if (pr != 0) {
    if (pr == 1) {
      write_err("no memory");
    } else if (pr == 2) {
      write_err("bad number");
    } else if (pr == 3) {
      write_err("no elements");
    } else if (pr == 11) {
      write_err("cannot open file");
    } else if (pr == 12) {
      write_err("empty file");
    } else if (pr == 13) {
      write_err("not enough elements in file");
    } else {
      write_err("error");
    }
    return pr;
  }

  st.mean =
    static_cast<double>(st.sum_all) / static_cast<double>(st.total_elems);
  st.sigma = compute_sigma(all_elems, st.mean);

  int* sorted_all = nullptr;
  try {
    sorted_all = new int[all_elems.n];
  } catch (const std::bad_alloc&) {
    write_err("no memory");
    return 1;
  }

  for (size_t i = 0; i < all_elems.n; ++i) {
    sorted_all[i] = all_elems.a[i];
  }

  sort_ints(sorted_all, all_elems.n);
  double med_all = median_of_ints(sorted_all, all_elems.n);
  delete[] sorted_all;

  double med_len = median_of_lengths(seqs);
  if (std::isnan(med_len)) {
    write_err("no memory");
    return 1;
  }

  bool supported = true;

  auto out_one = [&](const char* t)
  {
    if (std::strcmp(t, "size") == 0) {
      std::cout << st.total_elems << "\n";
    } else if (std::strcmp(t, "median") == 0) {
      print_double_clean(med_all);
    } else if (std::strcmp(t, "maxln") == 0) {
      std::cout << st.max_len << "\n";
    } else if (std::strcmp(t, "maxseq") == 0) {
      print_seq(st.max_seq);
    } else if (std::strcmp(t, "minln") == 0) {
      std::cout << st.min_len << "\n";
    } else if (std::strcmp(t, "minseq") == 0) {
      print_seq(st.min_seq);
    } else if (std::strcmp(t, "negative") == 0) {
      std::cout << st.neg_cnt << "\n";
    } else if (std::strcmp(t, "positive") == 0) {
      std::cout << st.pos_cnt << "\n";
    } else if (std::strcmp(t, "medianln") == 0) {
      print_double_clean(med_len);
    } else if (std::strcmp(t, "empty") == 0) {
      std::cout << st.empty_cnt << "\n";
    } else if (std::strcmp(t, "sum-negative") == 0) {
      std::cout << st.sum_neg << "\n";
    } else if (std::strcmp(t, "sum-positive") == 0) {
      std::cout << st.sum_pos << "\n";
    } else if (std::strcmp(t, "average") == 0) {
      print_double_clean(st.mean);
    } else if (std::strcmp(t, "sigma") == 0) {
      std::cout << std::setprecision(15) << st.sigma << "\n";
    } else if (std::strcmp(t, "dobsov") == 0) {
      std::cout << st.dobsov << "\n";
    } else {
      supported = false;
    }
  };

  if (std::strcmp(trait, "all") == 0) {
    const char* order[] = {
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
      "dobsov"
    };

    for (size_t i = 0; i < sizeof(order) / sizeof(order[0]); ++i) {
      out_one(order[i]);
    }

    if (!supported) {
      std::cout << "<NOT SUPPORT>\n";
    }

    return 0;
  }

  out_one(trait);
  if (!supported) {
    std::cout << "<NOT SUPPORT>\n";
  }

  return 0;
}

int main(int argc, char** argv)
{
  return shaykhraziev::run(argc, argv);
}
