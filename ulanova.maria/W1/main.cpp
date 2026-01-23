#include <iostream>
namespace ulanova
{
  struct Num
  {
    int * data;
    size_t size;
  };
  void freeNum(Num* nums, size_t count)
  {
    for (size_t i=0; i < count; ++i)
    {
      delete[] nums[i].data;
    }
    delete[] nums;
  }
}
int main()
{
}
