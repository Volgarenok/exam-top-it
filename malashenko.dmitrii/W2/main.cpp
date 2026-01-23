#include <iostream>
#include <fstream>
#include <cstring>
#include <vector>
#include <new>

namespace malashenklo
{

  struct BigArr
  {
    BigArr(int **arr, size_t *lens, size_t seq_count);
    ~BigArr();

    size_t size() const;
    size_t maxln() const;
    size_t positive() const;
    size_t empty() const;

  private:
    int **arrays_;
    size_t *lens_;
    size_t seq_count_;
  };

  BigArr::BigArr(int **arr, size_t *lens, size_t seq_count)
      : arrays_(seq_count ? new int *[seq_count] : nullptr),
        lens_(seq_count ? new size_t[seq_count] : nullptr),
        seq_count_(seq_count)
  {
    for (size_t i = 0; i < seq_count_; ++i)
    {
      lens_[i] = lens[i];
      if (lens[i] == 0)
      {
        arrays_[i] = nullptr;
        continue;
      }
      arrays_[i] = new int[lens[i]];
      for (size_t j = 0; j < lens[i]; ++j)
        arrays_[i][j] = arr[i][j];
    }
  }

  BigArr::~BigArr()
  {
    for (size_t i = 0; i < seq_count_; ++i)
      delete[] arrays_[i];
    delete[] arrays_;
    delete[] lens_;
  }

  size_t BigArr::size() const
  {
    size_t sum = 0;
    for (size_t i = 0; i < seq_count_; ++i)
      sum += lens_[i];
    return sum;
  }

  size_t BigArr::maxln() const
  {
    size_t maxLen = 0;
    for (size_t i = 0; i < seq_count_; ++i)
      if (lens_[i] > maxLen)
        maxLen = lens_[i];
    return maxLen;
  }

  size_t BigArr::positive() const
  {
    size_t count = 0;
    for (size_t i = 0; i < seq_count_; ++i)
      for (size_t j = 0; j < lens_[i]; ++j)
        if (arrays_[i][j] > 0)
          ++count;
    return count;
  }

  size_t BigArr::empty() const
  {
    size_t count = 0;
    for (size_t i = 0; i < seq_count_; ++i)
      if (lens_[i] == 0)
        ++count;
    return count;
  }

  size_t getIndexOfFunc(const char *const allTraits[], size_t len, const char *trait)
  {
    for (size_t i = 0; i < len; ++i)
      if (std::strcmp(trait, allTraits[i]) == 0)
        return i;
    return len;
  }

  void freeArrays(int **arrays, size_t *lens, size_t count)
  {
    if (!arrays || !lens)
      return;
    for (size_t i = 0; i < count; ++i)
      delete[] arrays[i];
    delete[] arrays;
    delete[] lens;
  }

}

int main(int argc, char *argv[])
{
  using namespace malashenklo;

  if (argc < 4)
  {
    std::cerr << "Usage: " << argv[0] << " trait output input1 [input2 ...]\n";
    return 4;
  }

  const char *trait = argv[1];
  const char *output_file = argv[2];

  constexpr size_t cmd_count = 4;
  using trait_t = size_t (BigArr::*)() const;
  trait_t trait_methods[cmd_count] = {&BigArr::size, &BigArr::empty, &BigArr::positive, &BigArr::maxln};
  const char *const allTraits[cmd_count] = {"size", "empty", "positive", "maxln"};

  size_t trait_idx = getIndexOfFunc(allTraits, cmd_count, trait);
  bool supported = trait_idx != cmd_count;

  int exit_code = 0;
  size_t seq_count = 0;
  size_t capacity = 8;

  int **arrays = nullptr;
  size_t *lens = nullptr;

  try
  {
    arrays = new int *[capacity];
    lens = new size_t[capacity];
  }
  catch (...)
  {
    return 1;
  }

  bool any_element = false;
  bool any_empty_file = false;
  bool incomplete_sequence = false;

  std::ofstream fout(output_file);
  if (!fout)
  {
    freeArrays(arrays, lens, seq_count);
    std::cerr << "Cannot open output file\n";
    return 11;
  }

  for (int f = 3; f < argc; ++f)
  {
    std::ifstream fin(argv[f]);
    if (!fin)
    {
      exit_code = 11;
      continue;
    }

    bool file_empty = true;

    while (true)
    {
      size_t n;
      if (!(fin >> n))
      {
        if (fin.eof())
          break;
        incomplete_sequence = true;
        break;
      }

      file_empty = false;

      if (seq_count == capacity)
      {
        capacity *= 2;
        int **new_arrays = new int *[capacity];
        size_t *new_lens = new size_t[capacity];
        for (size_t i = 0; i < seq_count; ++i)
        {
          new_arrays[i] = arrays[i];
          new_lens[i] = lens[i];
        }
        delete[] arrays;
        delete[] lens;
        arrays = new_arrays;
        lens = new_lens;
      }

      lens[seq_count] = n;
      arrays[seq_count] = (n ? new int[n] : nullptr);

      for (size_t i = 0; i < n; ++i)
      {
        if (!(fin >> arrays[seq_count][i]))
        {
          incomplete_sequence = true;
          break;
        }
        any_element = true;
      }

      for (size_t i = 0; i < n; ++i)
      {
        if (i > 0)
          fout << ' ';
        fout << arrays[seq_count][i];
      }
      fout << '\n';

      ++seq_count;
    }

    if (file_empty)
      any_empty_file = true;
  }

  if (!any_element)
    exit_code = 3;
  else if (any_empty_file)
    exit_code = 12;
  else if (incomplete_sequence)
    exit_code = 13;

  if (supported && seq_count > 0)
  {
    try
    {
      BigArr big(arrays, lens, seq_count);
      size_t result = (big.*trait_methods[trait_idx])();
      std::cout << result << "\n";
    }
    catch (const std::bad_alloc &)
    {
      freeArrays(arrays, lens, seq_count);
      return 1;
    }
  }
  else if (!supported)
  {
    std::cerr << "<NOT SUPPORT>\n";
  }

  freeArrays(arrays, lens, seq_count);
  return exit_code;
}
