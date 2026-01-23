#include "seqs_operations.hpp"
#include <iostream>

void khasnulin::size(std::ostream &out, seq **seqs, size_t size)
{
  size_t total = 0;
  for (size_t i = 0; i < size; ++i)
  {
    total += seqs[i]->size;
  }
  out << total;
}

void khasnulin::median(std::ostream &out, seq **seqs, size_t size)
{
  size_t total = 0;
  for (size_t i = 0; i < size; ++i)
  {
    total += seqs[i]->size;
  }

  if (total == 0)
  {
    out << "0.0";
    return;
  }

  int *all = new int[total];

  size_t idx = 0;
  for (size_t i = 0; i < size; ++i)
  {
    for (size_t j = 0; j < seqs[i]->size; ++j)
    {
      all[idx++] = seqs[i]->nums[j];
    }
  }

  for (size_t i = 0; i < total - 1; ++i)
  {
    for (size_t j = 0; j < total - 1 - i; ++j)
    {
      if (all[j] > all[j + 1])
      {
        int tmp = all[j];
        all[j] = all[j + 1];
        all[j + 1] = tmp;
      }
    }
  }

  double med;
  if (total % 2 == 0)
  {
    size_t mid1 = total / 2 - 1;
    size_t mid2 = total / 2;
    med = (double(all[mid1]) + double(all[mid2])) / 2.0;
  }
  else
  {
    med = double(all[total / 2]);
  }

  out << med;

  delete[] all;
}

void khasnulin::maxln(std::ostream &out, seq **seqs, size_t size)
{
  if (size == 0)
  {
    out << "0";
    return;
  }

  size_t max_len = seqs[0]->size;
  for (size_t i = 1; i < size; ++i)
  {
    if (seqs[i]->size > max_len)
    {
      max_len = seqs[i]->size;
    }
  }
  out << max_len;
}

void khasnulin::maxseq(std::ostream &out, seq **seqs, size_t size)
{
  if (size == 0)
  {
    out << "0";
    return;
  }

  seq *longest = seqs[0];
  for (size_t i = 1; i < size; ++i)
  {
    if (seqs[i]->size > longest->size)
    {
      longest = seqs[i];
    }
  }

  out << longest->size;
  for (size_t i = 0; i < longest->size; ++i)
  {
    out << ' ' << longest->nums[i];
  }
}

void khasnulin::minln(std::ostream &out, seq **seqs, size_t size)
{
  if (size == 0)
  {
    out << "0";
    return;
  }

  size_t min_len = seqs[0]->size;
  for (size_t i = 1; i < size; ++i)
  {
    if (seqs[i]->size < min_len)
    {
      min_len = seqs[i]->size;
    }
  }
  out << min_len;
}

void khasnulin::minseq(std::ostream &out, seq **seqs, size_t size)
{
  if (size == 0)
  {
    out << "0";
    return;
  }

  seq *shortest = seqs[0];
  for (size_t i = 1; i < size; ++i)
  {
    if (seqs[i]->size < shortest->size)
    {
      shortest = seqs[i];
    }
  }

  out << shortest->size;
  for (size_t i = 0; i < shortest->size; ++i)
  {
    out << ' ' << shortest->nums[i];
  }
}

void khasnulin::negative(std::ostream &out, seq **seqs, size_t size)
{
  size_t count = 0;
  for (size_t i = 0; i < size; ++i)
  {
    for (size_t j = 0; j < seqs[i]->size; ++j)
    {
      if (seqs[i]->nums[j] < 0)
        ++count;
    }
  }
  out << count;
}

void khasnulin::positive(std::ostream &out, seq **seqs, size_t size)
{
  size_t count = 0;
  for (size_t i = 0; i < size; ++i)
  {
    for (size_t j = 0; j < seqs[i]->size; ++j)
    {
      if (seqs[i]->nums[j] > 0)
        ++count;
    }
  }
  out << count;
}

void khasnulin::medianln(std::ostream &out, seq **seqs, size_t size)
{
  if (size == 0)
  {
    out << "0.0";
    return;
  }

  size_t *lengths = new size_t[size];
  for (size_t i = 0; i < size; ++i)
  {
    lengths[i] = seqs[i]->size;
  }

  for (size_t i = 0; i < size - 1; ++i)
  {
    for (size_t j = 0; j < size - 1 - i; ++j)
    {
      if (lengths[j] > lengths[j + 1])
      {
        size_t tmp = lengths[j];
        lengths[j] = lengths[j + 1];
        lengths[j + 1] = tmp;
      }
    }
  }

  double med;
  if (size % 2 == 0)
  {
    size_t mid1 = size / 2 - 1;
    size_t mid2 = size / 2;
    med = (static_cast<double>(lengths[mid1]) + static_cast<double>(lengths[mid2])) / 2.0;
  }
  else
  {
    med = static_cast<double>(lengths[size / 2]);
  }

  out << med;

  delete[] lengths;
}

void khasnulin::empty(std::ostream &out, seq **seqs, size_t size)
{
  size_t count = 0;
  for (size_t i = 0; i < size; ++i)
  {
    if (seqs[i]->size == 0)
      ++count;
  }
  out << count;
}

void khasnulin::sum_negative(std::ostream &out, seq **seqs, size_t size)
{
  long long total = 0;
  for (size_t i = 0; i < size; ++i)
  {
    for (size_t j = 0; j < seqs[i]->size; ++j)
    {
      if (seqs[i]->nums[j] < 0)
        total += seqs[i]->nums[j];
    }
  }
  out << total;
}

void khasnulin::sum_positive(std::ostream &out, seq **seqs, size_t size)
{
  long long total = 0;
  for (size_t i = 0; i < size; ++i)
  {
    for (size_t j = 0; j < seqs[i]->size; ++j)
    {
      if (seqs[i]->nums[j] > 0)
        total += seqs[i]->nums[j];
    }
  }
  out << total;
}

void khasnulin::average(std::ostream &out, seq **seqs, size_t size)
{
  long long sum = 0;
  size_t count = 0;

  for (size_t i = 0; i < size; ++i)
  {
    for (size_t j = 0; j < seqs[i]->size; ++j)
    {
      sum += seqs[i]->nums[j];
      ++count;
    }
  }

  if (count == 0)
  {
    out << "0.0";
    return;
  }

  double avg = static_cast<double>(sum) / static_cast<double>(count);
  out << avg;
}

void khasnulin::dobsov(std::ostream &out, seq **seqs, size_t size)
{
  size_t count = 0;
  for (size_t i = 0; i < size; ++i)
  {
    long long seq_sum = 0;
    for (size_t j = 0; j < seqs[i]->size; ++j)
    {
      seq_sum += seqs[i]->nums[j];
    }
    if (seq_sum < 61)
    {
      ++count;
    }
  }
  out << count;
}
