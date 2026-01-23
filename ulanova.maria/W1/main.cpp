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
  bool checkArguments(int argc, char* argv[])
  {
    if (argc != 2 )
    {
      std::cerr << "Error wrong number arg\n";
      return false;
    }
    return true;
  }
}
int main()
{
}
