#include "traits.hpp"

#include <sequence_io.hpp>

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <limits>
#include <ostream>
#include <vector>

namespace alekseev
{

void updateResultsForSequence(const Sequence& seq, TraitResults& results)
{
  const std::size_t len = seq.items.size();
  results.size += len;
  results.lengths.push_back(len);

  if (len == 0)
  {
    ++results.empty;
  }

  if (!results.has_maxln || (len > results.maxln))
  {
    results.has_maxln = true;
    results.maxln = len;
    results.maxseq_items = seq.items;
  }

  if (!results.has_minln || (len < results.minln))
  {
    results.has_minln = true;
    results.minln = len;
    results.minseq_items = seq.items;
  }

  long long sum = 0;
  for (std::vector< int >::const_reference v : seq.items)
  {
    sum += v;
    results.all_items.push_back(v);

    if (v > 0)
    {
      ++results.positive;
      results.sum_positive += v;
    }
    else if (v < 0)
    {
      ++results.negative;
      results.sum_negative += v;
    }
  }

  if (sum < 61)
  {
    ++results.dobsov;
  }
}

namespace
{

bool computeMedianOfSorted(const std::vector< double >& values, double& median)
{
  if (values.empty())
  {
    return false;
  }

  const std::size_t n = values.size();
  if ((n % 2) == 1)
  {
    median = values[n / 2];
    return true;
  }

  const double lo = values[n / 2 - 1];
  const double hi = values[n / 2];
  median = (lo + hi) / 2.0;
  return true;
}

}  // namespace

bool computeAverage(const TraitResults& results, double& value)
{
  if (results.all_items.empty())
  {
    return false;
  }

  long double sum = 0;
  for (std::vector< int >::const_reference v : results.all_items)
  {
    sum += static_cast< long double >(v);
  }

  const long double n = static_cast< long double >(results.all_items.size());
  value = static_cast< double >(sum / n);
  return true;
}

bool computeSigma(const TraitResults& results, double& value)
{
  if (results.all_items.empty())
  {
    return false;
  }

  double avg = 0.0;
  if (!computeAverage(results, avg))
  {
    return false;
  }

  long double sum_sq = 0;
  for (std::vector< int >::const_reference v : results.all_items)
  {
    const long double d = static_cast< long double >(v) - static_cast< long double >(avg);
    sum_sq += d * d;
  }

  const long double n = static_cast< long double >(results.all_items.size());
  const long double variance = sum_sq / n;
  value = std::sqrt(static_cast< double >(variance));
  return true;
}

bool computeMedianAll(const TraitResults& results, double& value)
{
  if (results.all_items.empty())
  {
    return false;
  }

  std::vector< double > values;
  values.reserve(results.all_items.size());
  for (std::vector< int >::const_reference v : results.all_items)
  {
    values.push_back(static_cast< double >(v));
  }

  std::sort(values.begin(), values.end());
  return computeMedianOfSorted(values, value);
}

bool computeMedianLengths(const TraitResults& results, double& value)
{
  if (results.lengths.empty())
  {
    return false;
  }

  std::vector< double > values;
  values.reserve(results.lengths.size());
  for (std::vector< std::size_t >::const_reference v : results.lengths)
  {
    values.push_back(static_cast< double >(v));
  }

  std::sort(values.begin(), values.end());
  return computeMedianOfSorted(values, value);
}

void printDouble(std::ostream& out, double value)
{
  out << std::setprecision(std::numeric_limits< double >::max_digits10) << value;
}

}  // namespace alekseev
