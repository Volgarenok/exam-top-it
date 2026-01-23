#include <iostream>
#include <cstring>

namespace malashenklo {
  struct BigArr {
    BigArr(int ** arr, size_t * lens, size_t seq_count);
    size_t size() const;
    size_t maxln() const;
    size_t positive() const;
    size_t empty() const;
    ~BigArr();
  private:
    int ** arrays_;
    size_t * lens_;
    size_t seq_count_;
  };

  BigArr::BigArr(int ** arr, size_t * lens, size_t seq_count):
    arrays_(seq_count ? new int * [seq_count] : nullptr),
    lens_(seq_count ? new size_t [seq_count] : nullptr),
    seq_count_(seq_count)
  {
    for (size_t i = 0; i < seq_count_; ++i)
    {
      size_t len = lens[i];
      lens_[i] = len;
      if (len == 0)
      {
        arrays_[i] = nullptr;
        continue;
      }
      arrays_[i] = new int[len];
      for (size_t j = 0; j < len; ++j)
      {
        arrays_[i][j] = arr[i][j];
      }
    }
  }

  BigArr::~BigArr()
  {
    for (size_t i = 0; i < seq_count_; ++i)
    {
      delete[] arrays_[i];
    }
    delete[] arrays_;
    delete[] lens_;
  }

  size_t BigArr::size() const
  {
    size_t sum = 0;
    for (size_t i = 0; i < seq_count_; ++i)
    {
      sum+=lens_[i];
    }
    return sum;
  }

  size_t BigArr::maxln() const
  {
    if (seq_count_ == 0)
    {
      return 0;
    }
    size_t maxLen = lens_[0];
    for (size_t i = 0; i < seq_count_; ++i)
    {
      maxLen = std::max(maxLen, lens_[i]);
    }
    return maxLen;
  }

  size_t BigArr::positive() const
  {
    size_t count = 0;
    for (size_t i = 0; i < seq_count_; ++i)
    {
      for (size_t j = 0; j < lens_[i]; ++j)
      {
        if (arrays_[i][j] > 0)
        {
          ++count;
        }
      }
    }
    return count;
  }

  size_t BigArr::empty() const
  {
    size_t count = 0;
    for (size_t i = 0; i < seq_count_; ++i)
    {
      if (lens_[i] == 0)
      {
        ++count;
      }
    }
    return count;
  }

  size_t getIndexOfFunc(const char * const allTraits[], size_t len, const char * trait)
  {
  for (size_t i = 0; i < len; ++i)
  {
    bool matching = strlen(trait) == strlen(allTraits[i]);
    matching = matching && !strcmp(trait, allTraits[i]);
    if (matching)
    {
      return i;
    }
  }
  return len;
  }

  void freeArrays(int** arrays, size_t* lens, size_t count) {
    if (!arrays || !lens) return;
    for (size_t i = 0; i < count; ++i)
        delete[] arrays[i];
    delete[] arrays;
    delete[] lens;
  }

}

int main(int argc, char* argv[])
{
    namespace mal = malashenklo;

    if (argc != 2)
    {
        std::cerr << "Invalid arguments\n";
        return 4;
    }

    const char* trait = argv[1];
    constexpr size_t cmd_count = 4;
    using trait_t = size_t (mal::BigArr::*)() const;
    trait_t trait_methods[cmd_count] = { &mal::BigArr::size, &mal::BigArr::empty, &mal::BigArr::positive, &mal::BigArr::maxln };
    const char* const allTraits[cmd_count] = { "size", "empty", "positive", "maxln" };

    size_t trait_idx = mal::getIndexOfFunc(allTraits, cmd_count, trait);
    if (trait_idx == cmd_count)
    {
      std::cout << "<NOT SUPPORT>\n";
      return 5;
    }

    size_t capacity = 8;
    size_t seq_count = 0;

    int** arrays = nullptr;
    size_t* lens = nullptr;

    try {
      arrays = new int*[capacity];
      lens = new size_t[capacity];
    } catch (...) {
      return 1;
    }

    bool any_input = false;
    bool any_element = false;

    while (true)
    {
      size_t n;
      if (!(std::cin >> n))
      {
        if (std::cin.eof()) break;
        std::cerr << "Invalid number\n";
        mal::freeArrays(arrays, lens, seq_count);
        return 2;
      }
      any_input = true;

      if (seq_count == capacity)
      {
        capacity *= 2;
        try {
          int** new_arrays = new int*[capacity];
          size_t* new_lens = new size_t[capacity];
          for (size_t i = 0; i < seq_count; ++i)
          {
            new_arrays[i] = arrays[i];
            new_lens[i] = lens[i];
          }
          delete[] arrays;
          delete[] lens;
          arrays = new_arrays;
          lens = new_lens;
        } catch (...) {
          mal::freeArrays(arrays, lens, seq_count);
          return 1;
        }
      }

      lens[seq_count] = n;
      arrays[seq_count] = (n ? new int[n] : nullptr);
      for (size_t i = 0; i < n; ++i)
      {
        if (!(std::cin >> arrays[seq_count][i]))
        {
          std::cerr << "Invalid element\n";
          mal::freeArrays(arrays, lens, seq_count + 1);
          return 2;
        }
        any_element = true;
      }

      ++seq_count;
    }

    if (!any_input)
    {
      mal::freeArrays(arrays, lens, seq_count);
      return 6;
    }
    if (!any_element)
    {
      mal::freeArrays(arrays, lens, seq_count);
      return 3;
    }
    try {
      mal::BigArr big(arrays, lens, seq_count);

      size_t result = (big.*trait_methods[trait_idx])();
      std::cout << result << "\n";
    } catch (const std::bad_alloc&) {
      mal::freeArrays(arrays, lens, seq_count);
      return 1;
    }

    for (size_t i = 0; i < seq_count; ++i)
    {
      delete[] arrays[i];
    }
    delete[] arrays;
    delete[] lens;

    return 0;
}

