#include "utils.hpp"
#include "seqs_array_operations.hpp"
#include <cstring>
#include <iostream>

int khasnulin::findCmd(const char **cmds, size_t size, char *curr_cmd)
{
  for (size_t i = 0; i < size; i++)
  {
    if (std::strcmp(cmds[i], curr_cmd) == 0)
    {
      return i;
    }
  }
  return -1;
}

void khasnulin::printSeqs(std::ostream &out, seq **seqs, size_t size)
{
  for (size_t i = 0; i < size; i++)
  {
    out << seqs[i]->size;
    for (size_t j = 0; j < seqs[i]->size; j++)
    {

      out << " " << seqs[i]->nums[j];
    }
    out << "\n";
  }
}

int khasnulin::readFromFile(std::istream &in, seq ***seqs, size_t &seqsSize)
{
  int n = 0;
  int i = 0;
  int curr_num = 0;
  while (!in.eof())
  {
    if (in >> n && n > 0)
    {
      seq *newSeq = makeSeq(n);
      addSeq(seqs, seqsSize, newSeq);
      seqsSize++;
      for (i = 0; i < n; i++)
      {
        if (!in.eof() && in >> curr_num)
        {
          (*seqs)[seqsSize - 1]->nums[i] = curr_num;
        }
        else if (!in.eof())
        {
          std::cerr << "subsequence must consists only of numbers\n";
          return 2;
        }
        else
        {
          std::cerr << "read end of file but expected sequence elements\n";
          return 13;
        }
      }
    }
    else if (!in.fail())
    {
      std::cerr << "count of numbers must be a positive number\n";
      return 2;
    }
    else if (!in.eof())
    {
      std::cerr << "cant read count of numbers\n";
      return 2;
    }
  }
  if (!n)
  {
    std::cerr << "empty input\n";
    return 12;
  }
  return 0;
}
