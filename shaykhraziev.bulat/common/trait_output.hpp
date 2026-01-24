#ifndef SHAYKHRAZIEV_TRAIT_OUTPUT_HPP
#define SHAYKHRAZIEV_TRAIT_OUTPUT_HPP

#include "stats.hpp"
#include "seq_list.hpp"
#include "int_list.hpp"

namespace shaykhraziev
{

  void output_trait(
    const char* trait,
    const Stats& st,
    double med_all,
    double med_len
  );

  void output_all_traits(
    const Stats& st,
    double med_all,
    double med_len
  );

}

#endif

