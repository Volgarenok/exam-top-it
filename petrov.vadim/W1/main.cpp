#include <iostream>
#include <cstddef>

namespace petrov
{
  int** extendSeq(int** old, size_t k);
  int* extendLen(int* old, size_t k);
  size_t size();

}


int main(int argc, char** argv)
{
  if(argc != 2)
  {
    std::cerr << "Only one argument\n";
    return 4;
  }
  char* trait = argv[1];

  const char* h[16];
  h[0]="size";
  h[1]="median";
  h[2]="maxln";
  h[3]="maxseq";
  h[4]="minln";
  h[5]="minseq";
  h[6]="negative";
  h[7]="positive";
  h[8]="medianln";
  h[9]="empty";
  h[10]="sum-negative";
  h[11]="sum-positive";
  h[12]="average";
  h[13]="sigma";
  h[14]="dobsov";
  h[15]="all";

  for(size_t i = 0; i < 12; ++i)
  {
    if(trait == h[i])
    {
      break;
    }
    std::cerr << "bad haracteristic\n";
    return 5;
  }

  int** seqs = nullptr;
  size_t* lens = nullptr;
  size_t scounts = 0;

  return 0;
}
