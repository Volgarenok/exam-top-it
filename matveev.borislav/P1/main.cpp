#include <iostream>
#include <cstring>
#include <cmath>

int main(int argc, char **argv)
{
  const char *trait = argv[1];
  long long n = 0, x = 0;
  long long total_count = 0;
  long long neg = 0, pos = 0;
  long long sum_neg = 0, sum_pos = 0;
  long long sum_all = 0;
  long long empty = 0;
  long long maxln = 0, minln = 1e18;
  long long seq_sum = 0;
  long long dobsov = 0;
  long long all[100000];
  long long all_sz = 0;
  long long maxseq[1000], minseq[1000];
  long long maxseq_n = 0, minseq_n = 0;
  long long lengths[10000];
  long long len_sz = 0;

  while (std::cin >> n)
  {
    lengths[len_sz++] = n;
    if (n == 0) empty++;

    if (n > maxln) maxln = n;
    if (n < minln) minln = n;

    seq_sum = 0;
    long long temp[1000];

    for (long long i = 0; i < n; i++)
    {
      std::cin >> x;
      temp[i] = x;

      all[all_sz++] = x;

      total_count++;
      sum_all += x;
      seq_sum += x;

      if (x < 0)
      {
        neg++;
        sum_neg += x;
      }
      if (x > 0)
      {
        pos++;
        sum_pos += x;
      }
    }

    if (seq_sum < 61) dobsov++;

    if (n > maxseq_n)
    {
      maxseq_n = n;
      for (long long i = 0; i < n; i++) maxseq[i] = temp[i];
    }

    if (n < minseq_n || minseq_n == 0)
    {
      minseq_n = n;
      for (long long i = 0; i < n; i++) minseq[i] = temp[i];
    }
  }
  for (long long i = 0; i < all_sz; i++)
    for (long long j = i + 1; j < all_sz; j++)
      if (all[j] < all[i])
      {
        long long t = all[i];
        all[i] = all[j];
        all[j] = t;
      }

  for (long long i = 0; i < len_sz; i++)
    for (long long j = i + 1; j < len_sz; j++)
      if (lengths[j] < lengths[i])
      {
        long long t = lengths[i];
        lengths[i] = lengths[j];
        lengths[j] = t;
      }

  if (!std::strcmp(trait, "size"))
    std::cout << total_count;

  else if (!std::strcmp(trait, "negative"))
    std::cout << neg;

  else if (!std::strcmp(trait, "positive"))
    std::cout << pos;

  else if (!std::strcmp(trait, "sum-negative"))
    std::cout << sum_neg;

  else if (!std::strcmp(trait, "sum-positive"))
    std::cout << sum_pos;

  else if (!std::strcmp(trait, "maxln"))
    std::cout << maxln;

  else if (!std::strcmp(trait, "minln"))
    std::cout << minln;

  else if (!std::strcmp(trait, "empty"))
    std::cout << empty;

  else if (!std::strcmp(trait, "dobsov"))
    std::cout << dobsov;

  else if (!std::strcmp(trait, "average"))
    std::cout << (double)sum_all / total_count;

  else if (!std::strcmp(trait, "median"))
  {
    if (all_sz % 2 == 1)
      std::cout << all[all_sz / 2];
    else
      std::cout << (all[all_sz/2 - 1] + all[all_sz/2]) / 2.0;
  }

  else if (!std::strcmp(trait, "medianln"))
  {
    if (len_sz % 2 == 1)
      std::cout << lengths[len_sz / 2];
    else
      std::cout << (lengths[len_sz/2 - 1] + lengths[len_sz/2]) / 2.0;
  }

  else if (!std::strcmp(trait, "maxseq"))
  {
    std::cout << maxseq_n;
    for (long long i = 0; i < maxseq_n; i++) std::cout << " " << maxseq[i];
  }

  else if (!std::strcmp(trait, "minseq"))
  {
    std::cout << minseq_n;
    for (long long i = 0; i < minseq_n; i++) std::cout << " " << minseq[i];
  }

  else if (!std::strcmp(trait, "sigma"))
  {
    double avg = (double)sum_all / total_count;
    double s = 0;
    for (long long i = 0; i < all_sz; i++)
      s += (all[i] - avg) * (all[i] - avg);
    std::cout << std::sqrt(s / total_count);
  }
}
