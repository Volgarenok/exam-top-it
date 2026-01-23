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
  bool readSize(std::istream& input, size_t& size, bool& emptyNum)
  {
    int num;
    if (!(input >> num))
    {
      return false;
    }

    if (num < 0)
    {
      std::cerr << "Error: Negative тгь size\n";
      return false;
    }

    size = static_cast<size_t>(num);
    emptyNum = (size == 0);
    return true;
  }
   int* readSequence(std::istream& input, size_t size)
  {
    if (size == 0)
    {
      return nullptr;
    }

    int* num = new (std::nothrow) int[size];
    if (!num)
    {
      return nullptr;
    }

    for (size_t i = 0; i < size; ++i)
    {
      if (!(input >> num[i]))
      {
        delete[] num;
        return nullptr;
      }
    }
    return num;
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
