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
      arrays_[i] = new int[len];
      for (size_t j = 0; j < len; ++i)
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

}




int main()
{

}
