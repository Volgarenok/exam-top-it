#include <iostream>
#include <cstddef>

namespace petrov
{
  int** extendSeq(int** old, size_t k);
  int* extendLen(int* old, size_t k);
  size_t size();

}

int* petrov::extendLen(int* old, size_t k)
{
  int* arr = nullptr;
  try
  {
    arr = new int[k + 5];
  }
  catch(...)
  {
    return nullptr;
  }

  for(size_t i =0; i < k; ++i)
  {
    arr[i] = old[i];
  }
  delete[] old;
  return arr;
}

int** petrov::extendSeq(int** old, size_t k)
{
  int** arr = nullptr;
  try
  {
    arr = new int*[k + 1];
  }
  catch(...)
  {
    return nullptr;
  }

  for(size_t i = 0; i < k; ++i)
  {
    arr[i] = old[i];
  }
  delete[] old;
  return arr;
}

int main(int argc, char** argv)
{
  if(argc != 2)
  {
    std::cerr << "Only one argument\n";
    return 4;
  }
  char* trait = argv[1];

  const char * h[] =
  {
    "size",
    "median",
    "maxln",
    "maxseq",
    "minln",
    "minseq",
    "negative",
    "positive",
    "medianln",
    "empty",
    "sum-negative",
    "sum-positive",
    "average",
    "sigma",
    "dobsov",
    "all"
  };

  for(size_t i = 0; i < 12; ++i)
  {
    if(trait == h[i])
    {
      break;
    }
    std::cerr << "bad input\n";
    return 5;
  }

  int** seqs = nullptr;
  size_t* lens = nullptr;
  size_t scounts = 0;


  return 0;
}
