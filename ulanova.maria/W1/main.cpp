#include <iostream>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <limits>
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
  int run(int argc, char* argv[])
  {
    if (!checkArguments(argc,argv))
    {
      return 4;
    }
    const char* trait = argv[1];
    if (std::strcmp(trait,"size")!=0)
    {
      std::cout<< "NOT SSUPPORT\n";
      return 0;
    }
    std::cout<< "0\n"
    return 0;
  }
}
int main(int argc, int argv)
{
  return ulanova::run(argc,argv);
}
