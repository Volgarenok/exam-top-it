#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>

namespace levkin
{
  long long **expand_double_ptr(long long **in, size_t old_sz, size_t new_sz);
  size_t *expand_size_t(size_t *in, size_t old_sz, size_t new_sz);

  size_t get_size(long long **arrofarr, size_t *lengths, size_t count);
  double get_median(long long **arrofarr, size_t *lengths, size_t count);
  size_t get_maxln(size_t *lengths, size_t count);
  void print_maxseq(long long **arrofarr, size_t *lengths, size_t count);
  size_t get_minln(size_t *lengths, size_t count);
  void print_minseq(long long **arrofarr, size_t *lengths, size_t count);
  size_t count_negative(long long **arrofarr, size_t *lengths, size_t count);
  size_t count_positive(long long **arrofarr, size_t *lengths, size_t count);
  double get_medianln(size_t *lengths, size_t count);
  size_t count_empty(size_t *lengths, size_t count);
  long long get_sum_negative(long long **arrofarr, size_t *lengths, size_t count);
  long long get_sum_positive(long long **arrofarr, size_t *lengths, size_t count);
  double get_average(long long **arrofarr, size_t *lengths, size_t count);
  double get_sigma(long long **arrofarr, size_t *lengths, size_t count);
  size_t count_dobsov(long long **arrofarr, size_t *lengths, size_t count);
  void print_all(long long **arrofarr, size_t *lengths, size_t count);

  int execute_trait(const std::string &trait, long long **arrofarr, size_t *lengths, size_t count);
} // namespace levkin

    int main(int argc, char *argv[])
{
  if (argc != 2)
  {
    std::cerr << "bad args\n";
    return 4;
  }

  std::string trait_req = argv[1];
  size_t capacity = 10, count = 0;
  long long **arrofarr = new long long *[capacity];
  size_t *lengths = new size_t[capacity];

  long long n;
  bool has_input = false;
  while (std::cin >> n)
  {
    has_input = true;
    if (n < 0)
    {
      std::cerr << "bad len\n";
      return 2;
    }
    if (count >= capacity)
    {
      arrofarr = levkin::expand_double_ptr(arrofarr, capacity, capacity * 2);
      lengths = levkin::expand_size_t(lengths, capacity, capacity * 2);
      capacity *= 2;
    }
    size_t len = static_cast<size_t>(n);
    lengths[count] = len;
    arrofarr[count] = new long long[len];
    for (size_t i = 0; i < len; ++i)
    {
      if (!(std::cin >> arrofarr[count][i]))
        return 7;
    }
    count++;
  }

  if (!has_input)
    return 6;
  if (levkin::get_size(arrofarr, lengths, count) == 0)
    return 3;

  int status = levkin::execute_trait(trait_req, arrofarr, lengths, count);

  for (size_t i = 0; i < count; i++)
    delete[] arrofarr[i];
  delete[] arrofarr;
  delete[] lengths;
  return status;
}

namespace levkin
{

int execute_trait(const std::string &trait, long long **arrofarr,
                  size_t *lengths, size_t count)
{
  const std::string traits[] = {
      "size",     "median", "maxln",        "maxseq",
      "minln",    "minseq", "negative",     "positive",
      "medianln", "empty",  "sum-negative", "sum-positive",
      "average",  "sigma",  "dobsov",       "all"};
  const int num_traits = 16;
  int idx = -1;
  for (int i = 0; i < num_traits; ++i)
  {
    if (traits[i] == trait)
    {
      idx = i;
      break;
    }
  }

  switch (idx)
  {
    case 0:
      std::cout << get_size(arrofarr, lengths, count) << "\n";
      break;
    case 1:
      std::cout << get_median(arrofarr, lengths, count) << "\n";
      break;
    case 2:
      std::cout << get_maxln(lengths, count) << "\n";
      break;
    case 3:
      print_maxseq(arrofarr, lengths, count);
      break;
    case 4:
      std::cout << get_minln(lengths, count) << "\n";
      break;
    case 5:
      print_minseq(arrofarr, lengths, count);
      break;
    case 6:
      std::cout << count_negative(arrofarr, lengths, count) << "\n";
      break;
    case 7:
      std::cout << count_positive(arrofarr, lengths, count) << "\n";
      break;
    case 8:
      std::cout << get_medianln(lengths, count) << "\n";
      break;
    case 9:
      std::cout << count_empty(lengths, count) << "\n";
      break;
    case 10:
      std::cout << get_sum_negative(arrofarr, lengths, count) << "\n";
      break;
    case 11:
      std::cout << get_sum_positive(arrofarr, lengths, count) << "\n";
      break;
    case 12:
      std::cout << get_average(arrofarr, lengths, count) << "\n";
      break;
    case 13:
      std::cout << get_sigma(arrofarr, lengths, count) << "\n";
      break;
    case 14:
      std::cout << count_dobsov(arrofarr, lengths, count) << "\n";
      break;
    case 15:
      print_all(arrofarr, lengths, count);
      break;
    default:
      std::cerr << "Unknown characteristic\n";
      return 5;
  }
  return 0;
}

size_t get_size(long long **arrofarr, size_t *lengths, size_t count)
{
  size_t total = 0;
  for (size_t i = 0; i < count; i++)
    total += lengths[i];
  return total;
}

double get_median(long long **arrofarr, size_t *lengths, size_t count)
{
  size_t total_size = get_size(arrofarr, lengths, count);
  long long *all = new long long[total_size];
  size_t curr = 0;
  for (size_t i = 0; i < count; i++)
    for (size_t j = 0; j < lengths[i]; j++)
      all[curr++] = arrofarr[i][j];

  std::sort(all, all + total_size);
  double res = (total_size % 2 == 0)
                   ? (all[total_size / 2 - 1] + all[total_size / 2]) / 2.0
                   : all[total_size / 2];
  delete[] all;
  return res;
}

size_t get_maxln(size_t *lengths, size_t count)
{
  size_t m = lengths[0];
  for (size_t i = 1; i < count; i++)
    if (lengths[i] > m)
      m = lengths[i];
  return m;
}

void print_maxseq(long long **arrofarr, size_t *lengths, size_t count)
{
  size_t idx = 0;
  for (size_t i = 1; i < count; i++)
    if (lengths[i] > lengths[idx])
      idx = i;
  std::cout << lengths[idx];
  for (size_t j = 0; j < lengths[idx]; j++)
    std::cout << " " << arrofarr[idx][j];
  std::cout << "\n";
}

size_t get_minln(size_t *lengths, size_t count)
{
  size_t m = lengths[0];
  for (size_t i = 1; i < count; i++)
    if (lengths[i] < m)
      m = lengths[i];
  return m;
}

void print_minseq(long long **arrofarr, size_t *lengths, size_t count)
{
  size_t idx = 0;
  for (size_t i = 1; i < count; i++)
    if (lengths[i] < lengths[idx])
      idx = i;
  std::cout << lengths[idx];
  for (size_t j = 0; j < lengths[idx]; j++)
    std::cout << " " << arrofarr[idx][j];
  std::cout << "\n";
}

size_t count_negative(long long **arrofarr, size_t *lengths, size_t count)
{
  size_t c = 0;
  for (size_t i = 0; i < count; i++)
    for (size_t j = 0; j < lengths[i]; j++)
      if (arrofarr[i][j] < 0)
        c++;
  return c;
}

size_t count_positive(long long **arrofarr, size_t *lengths, size_t count)
{
  size_t c = 0;
  for (size_t i = 0; i < count; i++)
    for (size_t j = 0; j < lengths[i]; j++)
      if (arrofarr[i][j] > 0)
        c++;
  return c;
}

double get_medianln(size_t *lengths, size_t count)
{
  size_t *temp = new size_t[count];
  for (size_t i = 0; i < count; i++)
    temp[i] = lengths[i];
  std::sort(temp, temp + count);
  double res = (count % 2 == 0) ? (temp[count / 2 - 1] + temp[count / 2]) / 2.0
                                : temp[count / 2];
  delete[] temp;
  return res;
}

size_t count_empty(size_t *lengths, size_t count)
{
  size_t c = 0;
  for (size_t i = 0; i < count; i++)
    if (lengths[i] == 0)
      c++;
  return c;
}

long long get_sum_negative(long long **arrofarr, size_t *lengths, size_t count)
{
  long long s = 0;
  for (size_t i = 0; i < count; i++)
    for (size_t j = 0; j < lengths[i]; j++)
      if (arrofarr[i][j] < 0)
        s += arrofarr[i][j];
  return s;
}

long long get_sum_positive(long long **arrofarr, size_t *lengths, size_t count)
{
  long long s = 0;
  for (size_t i = 0; i < count; i++)
    for (size_t j = 0; j < lengths[i]; j++)
      if (arrofarr[i][j] > 0)
        s += arrofarr[i][j];
  return s;
}

double get_average(long long **arrofarr, size_t *lengths, size_t count)
{
  size_t ts = get_size(arrofarr, lengths, count);
  long long sum = 0;
  for (size_t i = 0; i < count; i++)
    for (size_t j = 0; j < lengths[i]; j++)
      sum += arrofarr[i][j];
  return static_cast<double>(sum) / ts;
}

double get_sigma(long long **arrofarr, size_t *lengths, size_t count)
{
  size_t ts = get_size(arrofarr, lengths, count);
  double avg = get_average(arrofarr, lengths, count);
  double sum_sq_diff = 0;
  for (size_t i = 0; i < count; i++)
    for (size_t j = 0; j < lengths[i]; j++)
    {
      double diff = arrofarr[i][j] - avg;
      sum_sq_diff += diff * diff;
    }
  return std::sqrt(sum_sq_diff / ts);
}

size_t count_dobsov(long long **arrofarr, size_t *lengths, size_t count)
{
  size_t c = 0;
  for (size_t i = 0; i < count; i++)
  {
    long long s = 0;
    for (size_t j = 0; j < lengths[i]; j++)
      s += arrofarr[i][j];
    if (s < 61)
      c++;
  }
  return c;
}

void print_all(long long **arrofarr, size_t *lengths, size_t count)
{
  const std::string all_traits[] = {
      "size",         "median",       "maxln",    "maxseq",   "minln",
      "minseq",       "negative",     "positive", "medianln", "empty",
      "sum-negative", "sum-positive", "average",  "sigma",    "dobsov"};
  for (const auto &t : all_traits)
  {
    std::cout << t << ": ";
    execute_trait(t, arrofarr, lengths, count);
  }
}

long long **expand_double_ptr(long long **in, size_t old_sz, size_t new_sz)
{
  long long **out = new long long *[new_sz];
  for (size_t i = 0; i < old_sz; i++)
    out[i] = in[i];
  delete[] in;
  return out;
}

size_t *expand_size_t(size_t *in, size_t old_sz, size_t new_sz)
{
  size_t *out = new size_t[new_sz];
  for (size_t i = 0; i < old_sz; i++)
    out[i] = in[i];
  delete[] in;
  return out;
}
} // namespace levkin
