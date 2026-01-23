#include "trait_output.hpp"
#include "utils.hpp"
#include <iostream>
#include <cstring>
#include <iomanip>

void shaykhraziev::output_trait(
  const char* trait,
  const Stats& st,
  double med_all,
  double med_len
)
{
  if (std::strcmp(trait, "size") == 0) {
    std::cout << st.total_elems << "\n";
  } else if (std::strcmp(trait, "median") == 0) {
    print_double_clean(med_all);
  } else if (std::strcmp(trait, "maxln") == 0) {
    std::cout << st.max_len << "\n";
  } else if (std::strcmp(trait, "maxseq") == 0) {
    print_seq(st.max_seq);
  } else if (std::strcmp(trait, "minln") == 0) {
    std::cout << st.min_len << "\n";
  } else if (std::strcmp(trait, "minseq") == 0) {
    print_seq(st.min_seq);
  } else if (std::strcmp(trait, "negative") == 0) {
    std::cout << st.neg_cnt << "\n";
  } else if (std::strcmp(trait, "positive") == 0) {
    std::cout << st.pos_cnt << "\n";
  } else if (std::strcmp(trait, "medianln") == 0) {
    print_double_clean(med_len);
  } else if (std::strcmp(trait, "empty") == 0) {
    std::cout << st.empty_cnt << "\n";
  } else if (std::strcmp(trait, "sum-negative") == 0) {
    std::cout << st.sum_neg << "\n";
  } else if (std::strcmp(trait, "sum-positive") == 0) {
    std::cout << st.sum_pos << "\n";
  } else if (std::strcmp(trait, "average") == 0) {
    print_double_clean(st.mean);
  } else if (std::strcmp(trait, "sigma") == 0) {
    std::cout << std::setprecision(15) << st.sigma << "\n";
  } else if (std::strcmp(trait, "dobsov") == 0) {
    std::cout << st.dobsov << "\n";
  }
}

void shaykhraziev::output_all_traits(
  const Stats& st,
  double med_all,
  double med_len
)
{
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
    output_trait(order[i], st, med_all, med_len);
  }
}
