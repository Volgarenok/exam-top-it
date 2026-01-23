#include <iostream>
#include <fstream>
#include <cstring>

namespace goltsov
{
  double my_abs(double x)
  {
    return x < 0.0 ? -x : x;
  }

  double sqrt_newton(double x);

  int* sort(int* a, size_t n)
  {
    for (size_t i = 0; i < n; ++i)
    {
      for (size_t j = i + 1; j < n; ++j)
      {
        if (a[j] < a[i])
        {
          int temp = a[i];
          a[i] = a[j];
          a[j] = temp;
        }
      }
    }
    return a;
  }

  double median(int* a, size_t n)
  {
    if (n % 2 == 0)
    {
      return static_cast<double>(a[n/2] + a[n/2 - 1]) / 2.0;
    }
    else
    {
      return static_cast<double>(a[n/2]);
    }
  }

  int sumMas(int* a, size_t n)
  {
    int sum = 0;
    for (size_t i = 0; i < n; ++i)
    {
      sum += a[i];
    }
    return sum;
  }

  double average(int* a, size_t n)
  {
    int sum = sumMas(a, n);
    return static_cast<double>(sum) / static_cast<double>(n);
  }

  double sigma(int* a, size_t n, double aver)
  {
    double sum = 0.0;
    for (size_t i = 0; i < n; ++i)
    {
      double diff = static_cast<double>(a[i]) - aver;
      sum += diff * diff;
    }
    return sqrt_newton(sum / static_cast<double>(n));
  }

  double sqrt_newton(double x)
  {
    if (x < 0.0)
    {
      throw 1;
    }
    if (x == 0.0 || x == 1.0)
    {
      return x;
    }
    double guess = x / 2.0;
    const double epsilon = 1e-10;
    while (my_abs(guess * guess - x) > epsilon)
    {
      guess = (guess + x / guess) / 2.0;
    }
    return guess;
  }

  int count_positive(int* a, size_t n)
  {
    int cnt = 0;
    for (size_t i = 0; i < n; ++i)
    {
      if (a[i] > 0)
      {
        ++cnt;
      }
    }
    return cnt;
  }

  int count_negative(int* a, size_t n)
  {
    int cnt = 0;
    for (size_t i = 0; i < n; ++i)
    {
      if (a[i] < 0)
      {
        ++cnt;
      }
    }
    return cnt;
  }
}

int* append_array(int* old, size_t old_n, int* new_vals, size_t new_n)
{
  int* res = new int[old_n + new_n];
  for (size_t i = 0; i < old_n; ++i)
    res[i] = old[i];
  for (size_t i = 0; i < new_n; ++i)
    res[old_n + i] = new_vals[i];
  delete[] old;
  return res;
}

int main(int argc, char** argv)
{
  if (argc < 4)
  {
    return 4;
  }

  const char* trait = argv[1];
  const char* output_file = argv[2];

  std::ofstream out(output_file);
  if (!out.is_open())
  {
    return 11;
  }

  size_t total_size = 0;
  int* all_el = nullptr;
  size_t empty = 0;

  for (int file_idx = 3; file_idx < argc; ++file_idx)
  {
    const char* filename = argv[file_idx];
    std::ifstream in(filename);
    if (!in.is_open())
    {
      delete[] all_el;
      return 12;
    }

    while (true)
    {
      size_t n = 0;
      if (!(in >> n))
      {
        if (in.eof())
        {
          break;
        }
        else
        {
          delete[] all_el;
          return 2;
        }
      }

      if (n == 0)
      {
        empty++;
        continue;
      }

      int* mas = nullptr;
      try
      {
        mas = new int[n];
      }
      catch (...)
      {
        delete[] all_el;
        return 1;
      }

      bool read_error = false;
      for (size_t i = 0; i < n; ++i)
      {
        if (!(in >> mas[i]))
        {
          read_error = true;
          break;
        }
      }

      if (read_error)
      {
        delete[] mas;
        delete[] all_el;
        return 2;
      }

      int* new_all = append_array(all_el, total_size, mas, n);
      delete[] mas;
      all_el = new_all;
      total_size += n;
    }

    in.close();
  }

  if (total_size == 0)
  {
    delete[] all_el;
    return 6;
  }

  goltsov::sort(all_el, total_size);

  double avg = goltsov::average(all_el, total_size);
  double sig = goltsov::sigma(all_el, total_size, avg);
  double med = goltsov::median(all_el, total_size);
  int pos = goltsov::count_positive(all_el, total_size);
  int neg = goltsov::count_negative(all_el, total_size);

  if (strcmp(trait, "size") == 0)
  {
    std::cout << total_size << '\n';
    out << total_size << '\n';
  }
  else if (strcmp(trait, "median") == 0)
  {
    std::cout << med << '\n';
    out << med << '\n';
  }
  else if (strcmp(trait, "average") == 0)
  {
    std::cout << avg << '\n';
    out << avg << '\n';
  }
  else if (strcmp(trait, "sigma") == 0)
  {
    std::cout << sig << '\n';
    out << sig << '\n';
  }
  else if (strcmp(trait, "positive") == 0)
  {
    std::cout << pos << '\n';
    out << pos << '\n';
  }
  else if (strcmp(trait, "negative") == 0)
  {
    std::cout << neg << '\n';
    out << neg << '\n';
  }
  else if (strcmp(trait, "empty") == 0)
  {
    std::cout << empty << '\n';
    out << empty << '\n';
  }
  else if (strcmp(trait, "all") == 0)
  {
    std::cout << total_size << ' ' << med << ' ' << avg << ' ' << sig << ' ' << empty << '\n';
    out << total_size << ' ' << med << ' ' << avg << ' ' << sig << ' ' << empty << '\n';
  }
  else if (strcmp(trait, "maxln") && strcmp(trait, "maxseq") && strcmp(trait, "minln") && strcmp(trait, "minseq")
    && strcmp(trait, "medianln") && strcmp(trait, "sum-negative") && strcmp(trait, "sum-positive") && strcmp(trait, "dobsov"))
  {
    delete[] all_el;
    return 5;
  }
  else
  {
    std::cout << "<NOT SUPPORT>" << '\n';
    out << "<NOT SUPPORT>" << '\n';
  }

  if (!out.good())
  {
    delete[] all_el;
    return 13;
  }

  out.close();
  delete[] all_el;
  return 0;
}
