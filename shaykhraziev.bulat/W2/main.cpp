#include <iostream>
#include <fstream>
#include <new>
#include <cmath>
#include <cstring>
#include <cstdint>

#include "../common/sequence.hpp"
#include "../common/seq_list.hpp"
#include "../common/int_list.hpp"
#include "../common/stats.hpp"
#include "../common/utils.hpp"
#include "../common/trait_output.hpp"

namespace shaykhraziev
{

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

int shaykhraziev::parse_one_stream(
  std::istream& in,
  std::ostream& out,
  SeqList& seqs,
  IntList& all_elems,
  Stats& st,
  bool& saw_any_token
)
{
  size_t n = 0;
  while (true) {
    if (!(in >> n)) {
      if (in.eof()) {
        return 0;
      }
      return 2;
    }

    saw_any_token = true;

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
  for (size_t i = 3; i < static_cast<size_t>(argc); ++i) {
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

  if (std::strcmp(trait, "all") == 0) {
    output_all_traits(st, med_all, med_len);
    return 0;
  }

  output_trait(trait, st, med_all, med_len);
  return 0;
}

int main(int argc, char** argv)
{
  return shaykhraziev::run(argc, argv);
}

