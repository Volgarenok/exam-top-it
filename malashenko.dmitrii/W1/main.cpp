#include <iostream>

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
    for (size_t i = 0; i < seq_count_; ++i) {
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
}




int main()
{

}
