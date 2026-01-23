#include <iostream>

namespace malashenklo {
  struct BigArr {
    BigArr(int ** arr, size_t * lens);
    size_t size() const;
    size_t maxln() const;
    size_t positive() const;
    size_t empty() const;
    ~BigArr();
  private:
    int ** arrays_;
    size_t * lens_;
  };
  
}




int main()
{

}
