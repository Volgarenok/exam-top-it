#ifndef SHAYKHRAZIEV_STATS_HPP
#define SHAYKHRAZIEV_STATS_HPP

#include <cstddef>
#include "sequence.hpp"

namespace shaykhraziev
{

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

}

#endif

