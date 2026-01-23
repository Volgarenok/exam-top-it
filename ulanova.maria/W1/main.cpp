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
      std::cerr << "Error: Negative size\n";
      return false;
    }

    size = static_cast<size_t>(num);
    emptyNum = (size == 0);
    return true;
  }
   int* readNum(std::istream& input, size_t size)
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
  bool countNums(std::istream& input, size_t& totalNums, size_t& totalElements)
  {
    totalNums = 0;
    totalElements = 0;

    while (true)
    {
      size_t size;
      bool empty;
      if (!readSize(input, size, empty))
      {
        break;
      }

      totalNums++;

      if (!empty)
      {
        int dummy;
        for (size_t i = 0; i < size; ++i)
        {
          if (!(input >> dummy))
          {
            std::cerr << "Error: Not enough elements in nums\n";
            return false;
          }
        }
        totalElements += size;
      }
    }
    if (totalNums == 0)
    {
      std::cerr << "Error: Empty input\n";
      return false;
    }
    if (totalElements == 0)
    {
      std::cerr << "Error: No elements in nums\n";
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
    size_t totalNums = 0;
    size_t totalElements = 0;
    if (!countNums(std::cin, totalnums, totalElements))
    {
      return 2;
    }
    std::cout << totalElements << "\n";

    return 0;
  }
  }
}
int main(int argc, int argv)
{
  return ulanova::run(argc,argv);
}
