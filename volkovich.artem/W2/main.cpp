#include <iostream>
#include <cstring>
#include <limits>
#include <algorithm>
#include <fstream>

namespace volkovich
{
  double median(int *seq, size_t seq_size);
}

double volkovich::median(int *seq, size_t seq_size)
{
  std::sort(seq, seq + seq_size);
  if (seq_size % 2 == 1)
  {

    return seq[seq_size / 2];
  }
  else
  {
    return (seq[seq_size] / 2.0 + seq[seq_size - 1] / 2.0) / 2.0;
  }
}

int main(int argc, char *argv[])
{
  if (argc < 4)
  {
    std::cerr << "Should be 1 arg";
    return 4;
  }
  char *par_type = argv[1];

  int **sequences = nullptr;
  size_t *lengths = nullptr;
  size_t seq_count = 0;
  size_t seq_capacity = 0;
  int x;
  int **tmp{};
  size_t *tmp_lengths{};
  int *seq{};
  for (int i = 3; i < argc; i++)
  {
    char *filename = argv[i];
    std::ifstream file(filename);
    if (!file.is_open())
    {
      std::cerr << "Can't open file";
      delete[] sequences;
      delete[] lengths;
      return 11;
    }
    if (file.tellg() == 0)
    {
      std::cerr << "Empty file";
      return 12;
    }
    while (file >> x)
    {
      size_t n = x;
      try
      {
        seq = new int[n];
      }
      catch (const std::bad_alloc &)
      {
        std::cerr << "Bad alloc";
        for (size_t i = 0; i < seq_count; i++)
        {
          delete[] sequences[i];
        }
        delete[] sequences;
        delete[] lengths;
        return 1;
      }
      for (size_t i = 0; i < n; i++)
      {
        if (!(file >> seq[i]))
        {
          std::cerr << "Bad file";
          delete[] seq;
          for (size_t i = 0; i < seq_count; i++)
          {
            delete[] sequences[i];
          }
          delete[] sequences;
          delete[] lengths;
          return 13;
        }
      }
      if (seq_count >= seq_capacity)
      {
        size_t new_capacity = seq_capacity == 0 ? 1 : seq_capacity + 1;
        try
        {
          tmp = new int *[new_capacity];
          tmp_lengths = new size_t[new_capacity];
        }
        catch (const std::bad_alloc &)
        {
          std::cerr << "Bad alloc";
          delete[] tmp;
          delete[] tmp_lengths;
          for (size_t i = 0; i < seq_count; i++)
          {
            delete[] sequences[i];
          }
          delete[] sequences;
          delete[] lengths;
          return 1;
        }
        for (size_t i = 0; i < seq_count; i++)
        {
          tmp[i] = sequences[i];
          tmp_lengths[i] = lengths[i];
        }
        delete[] sequences;
        delete[] lengths;
        sequences = tmp;
        lengths = tmp_lengths;
        seq_capacity = new_capacity;
      }
      sequences[seq_count] = seq;
      lengths[seq_count] = n;
      seq_count++;
    }
  }
  if (seq_count == 0)
  {
    std::cerr << "Null sequence";
    for (size_t i = 0; i < seq_count; i++)
    {
      delete[] sequences[i];
    }
    delete[] sequences;
    delete[] lengths;
    return 6;
  }
  bool notNull = false;
  for (size_t i = 0; i < seq_count; i++)
  {
    if (lengths[i] != 0)
    {
      notNull = true;
      break;
    }
  }
  if (!notNull)
  {
    std::cerr << "No elements";
    return 3;
  }

  char *output_filename = argv[2];
  std::ofstream output_file(output_filename);
  if (!output_file.is_open())
  {
    std::cerr << "Cannot open file";
    delete[] sequences;
    delete[] lengths;
    return 11;
  }
  for (size_t i = 0; i < seq_count; i++)
  {
    for (size_t j = 0; j < lengths[i]; j++)
    {
      output_file << sequences[i][j] << " ";
    }
    output_file << "\n";
  }

  if (strcmp(par_type, "size") == 0)
  {
    int s = 0;
    for (size_t i = 0; i < seq_count; i++)
    {
      s += lengths[i];
    }
    std::cout << s;
  }
  else if (strcmp(par_type, "median") == 0)
  {
    size_t all_nums_len = 0;
    int *all_nums{};
    for (size_t i = 0; i < seq_count; i++)
    {
      all_nums_len += lengths[i];
    }
    try
    {
      all_nums = new int[all_nums_len];
    }
    catch (const std::bad_alloc &)
    {
      std::cerr << "Bad alloc";
      for (size_t i = 0; i < seq_count; i++)
      {
        delete[] sequences[i];
      }
      delete[] sequences;
      delete[] lengths;
      return 1;
    }
    double mediana = volkovich::median(all_nums, all_nums_len);
    std::cout << mediana;
  }
  else if (strcmp(par_type, "maxln") == 0)
  {
    size_t max_len = 0;
    for (size_t i = 0; i < seq_count; i++)
    {
      if (lengths[i] > max_len)
      {
        max_len = lengths[i];
      }
    }
    std::cout << max_len;
  }
  else if (strcmp(par_type, "maxseq") == 0)
  {
    size_t max_len = 0;
    size_t max_ind = 0;
    for (size_t i = 0; i < seq_count; i++)
    {
      if (lengths[i] > max_len)
      {
        max_len = lengths[i];
        max_ind = i;
      }
    }
    std::cout << max_len << '\n';
    for (size_t i = 0; i < lengths[max_ind]; i++)
    {
      std::cout << sequences[max_ind][i] << ' ';
    }
  }
  else if (strcmp(par_type, "minseq") == 0)
  {
    size_t min_len = std::numeric_limits<size_t>::max();
    size_t min_ind = 0;
    for (size_t i = 0; i < seq_count; i++)
    {
      if (lengths[i] < min_len)
      {
        min_len = lengths[i];
        min_ind = i;
      }
    }
    std::cout << min_len << '\n';
    for (size_t i = 0; i < lengths[min_ind]; i++)
    {
      std::cout << sequences[min_ind][i] << ' ';
    }
  }
  else if (strcmp(par_type, "minln") == 0)
  {
    size_t min_len = std::numeric_limits<size_t>::max();
    for (size_t i = 0; i < seq_count; i++)
    {
      if (lengths[i] > min_len)
      {
        min_len = lengths[i];
      }
    }
    std::cout << min_len;
  }
  else if (strcmp(par_type, "negative") == 0)
  {
    size_t negs = 0;
    for (size_t i = 0; i < seq_count; i++)
    {
      for (size_t j = 0; j < lengths[i]; j++)
      {
        if (sequences[i][j] < 0)
        {
          negs += 1;
        }
      }
    }
    std::cout << negs;
  }
  else if (strcmp(par_type, "positive") == 0)
  {
    size_t pos = 0;
    for (size_t i = 0; i < seq_count; i++)
    {
      for (size_t j = 0; j < lengths[i]; j++)
      {
        if (sequences[i][j] > 0)
        {
          pos += 1;
        }
      }
    }
    std::cout << pos;
  }
  else if (strcmp(par_type, "empty") == 0)
  {
    size_t out = 0;
    for (size_t i = 0; i < seq_count; i++)
    {
      if (lengths[i] == 0)
      {
        out++;
      }
    }
    std::cout << out;
  }
  else if (strcmp(par_type, "dobsov") == 0)
  {
    size_t out = 0;
    for (size_t i = 0; i < seq_count; i++)
    {
      int sum = 0;
      for (size_t j = 0; j < lengths[i]; j++)
      {
        sum += sequences[i][j];
      }
      if (sum < 61)
      {
        out += 1;
      }
    }
    std::cout << out;
  }
  else if (strcmp(par_type, "sum-negative") == 0)
  {
    //   size_t out = 0;
    //   for (size_t i = 0;i<seq_count;i++) {
    //     for(size_t j=0;j<lengths[i];j++) {
    //       if
    //     }
    //   }
  }
  else
  {
    std::cout << "<NOT SUPPORT>";
    return 5;
  }

  for (size_t i = 0; i < seq_count; i++)
  {
    delete[] sequences[i];
  }
  delete[] sequences;
  delete[] lengths;
  std::cout << '\n';
  return 0;
}
