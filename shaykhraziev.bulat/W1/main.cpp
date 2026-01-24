#include <iostream>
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

  int parse_input(
    SeqList& seqs,
    IntList& all_elems,
    bool& input_empty,
    bool& all_empty_only,
    Stats& st
  );

  int run(const char* trait);

}

int shaykhraziev::parse_input(
  SeqList& seqs,
  IntList& all_elems,
  bool& input_empty,
  bool& all_empty_only,
  Stats& st
)
{
  input_empty = false;
  size_t n = 0;
  bool first = true;

  while (std::cin >> n) {
    if (first) {
      first = false;
    }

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
      if (!(std::cin >> xll)) {
        delete[] s.data;
        if (std::cin.fail() && !std::cin.eof()) {
          return 2;
        }
        return 7;
      }
      if (xll < INT32_MIN || xll > INT32_MAX) {
        delete[] s.data;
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
  }

  if (std::cin.fail() && !std::cin.eof()) {
    return 2;
  }

  if (first) {
    input_empty = true;
    return 6;
  }

  all_empty_only = (st.total_elems == 0);
  if (all_empty_only) {
    return 3;
  }

  return 0;
}

int shaykhraziev::run(const char* trait)
{
  if (!trait_in_list(trait)) {
    write_err("trait is not in list");
    return 5;
  }

  SeqList seqs;
  IntList all_elems;
  Stats st;

  bool input_empty = false;
  bool all_empty_only = false;
  int pr = parse_input(seqs, all_elems, input_empty, all_empty_only, st);
  if (pr != 0) {
    if (pr == 1) {
      write_err("no memory");
    } else if (pr == 2) {
      write_err("bad number");
    } else if (pr == 3) {
      write_err("no elements");
    } else if (pr == 6) {
      write_err("empty input");
    } else if (pr == 7) {
      write_err("not enough elements");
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
  if (argc != 2) {
    std::cerr << "bad args\n";
    return 4;
  }

  return shaykhraziev::run(argv[1]);
}

