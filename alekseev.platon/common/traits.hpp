#ifndef ALEKSEEV_PLATON_COMMON_TRAITS_HPP
#define ALEKSEEV_PLATON_COMMON_TRAITS_HPP

#include <cstddef>
#include <iosfwd>
#include <vector>

namespace alekseev
{

struct Sequence;

struct TraitResults
{
  std::size_t size = 0;
  std::size_t positive = 0;
  std::size_t negative = 0;
  std::size_t empty = 0;
  std::size_t dobsov = 0;

  long long sum_positive = 0;
  long long sum_negative = 0;

  bool has_maxln = false;
  bool has_minln = false;
  std::size_t maxln = 0;
  std::size_t minln = 0;

  std::vector< int > all_items;
  std::vector< std::size_t > lengths;

  std::vector< int > maxseq_items;
  std::vector< int > minseq_items;
};

void updateResultsForSequence(const Sequence& seq, TraitResults& results);

bool computeAverage(const TraitResults& results, double& value);
bool computeSigma(const TraitResults& results, double& value);
bool computeMedianAll(const TraitResults& results, double& value);
bool computeMedianLengths(const TraitResults& results, double& value);

void printDouble(std::ostream& out, double value);

}

#endif
