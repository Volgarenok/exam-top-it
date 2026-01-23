#include <cstring>
#include <iostream>

namespace khasnulin
{
  struct seq
  {
    size_t size;
    int *nums;
  };
  int *makeNums(size_t size);
  seq *makeSeq(size_t size);
  void clearSeqs(seq **seqs, size_t size);

  void addSeq(seq ***seqs, size_t oldSize, seq *newSeq);

  int findCmd(const char **cmds, size_t size, char *curr_cmd);

  void printSeqs(seq **seqs, size_t size);
}

int main(int argc, char **argv)
{
  using namespace khasnulin;
  size_t size = 16;
  const char *cmds[] = {"size",     "median",   "maxln",    "maxseq", "minln",        "minseq",
                        "negative", "positive", "medianln", "empty",  "sum-negative", "sum-positive ",
                        "average",  "sigma",    "dobsov",   "all"};
  if (argc != 2)
  {
    std::cerr << "incorrect args number, must be 1 argument\n";
    return 4;
  }
  int cmd_i = findCmd(cmds, size, argv[1]);
  if (cmd_i)
  {
    std::cerr << "unknown arg command\n";
    return 5;
  }
  int n = 0;

  int curr_num;
  int i;
  seq **seqs = nullptr;
  size_t seqsSize = 0;
  try
  {
    while (!std::cin.eof())
    {
      if (std::cin >> n && n > 0)
      {
        seq *newSeq = makeSeq(n);
        addSeq(&seqs, seqsSize, newSeq);
        seqsSize++;
        for (i = 0; i < n; i++)
        {
          if (!std::cin.eof() && std::cin >> curr_num)
          {
            seqs[seqsSize - 1]->nums[i] = curr_num;
          }
          else if (!std::cin.eof())
          {
            std::cerr << "subsequence must consists only of numbers\n";
            clearSeqs(seqs, seqsSize);
            return 2;
          }
          else
          {
            std::cerr << "read end of file but expected sequence elements\n";
            clearSeqs(seqs, seqsSize);
            return 7;
          }
        }
      }
      else if (!std::cin.fail())
      {
        std::cerr << "count of numbers must be a positive number\n";
        clearSeqs(seqs, seqsSize);
        return 2;
      }
      else if (!std::cin.eof())
      {
        std::cerr << "cant read count of numbers\n";
        clearSeqs(seqs, seqsSize);
        return 2;
      }
    }
  }
  catch (...)
  {
    std::cerr << "error in memory allocation\n";
    clearSeqs(seqs, seqsSize);
    return 1;
  }
  if (!n)
  {
    std::cerr << "empty input\n";
    clearSeqs(seqs, seqsSize);
    return 6;
  }
  printSeqs(seqs, seqsSize);
  clearSeqs(seqs, seqsSize);
}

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

int *khasnulin::makeNums(size_t size)
{
  return new int[size];
}

khasnulin::seq *khasnulin::makeSeq(size_t size)
{
  seq *s = new seq;
  s->size = size;
  try
  {
    s->nums = makeNums(size);
  }
  catch (...)
  {
    delete s;
    throw;
  }
  return s;
}

void khasnulin::clearSeqs(seq **seqs, size_t size)
{
  for (size_t i = 0; i < size; i++)
  {
    delete[] seqs[i]->nums;
    delete seqs[i];
  }
  delete[] seqs;
}

void khasnulin::addSeq(seq ***seqs, size_t oldSize, seq *newSeq)
{
  seq **newSeqs = new seq *[oldSize + 1];
  for (size_t i = 0; i < oldSize; i++)
  {
    newSeqs[i] = (*seqs)[i];
  }
  newSeqs[oldSize] = newSeq;
  delete[] *seqs;
  *seqs = newSeqs;
}

void khasnulin::printSeqs(seq **seqs, size_t size)
{
  for (size_t i = 0; i < size; i++)
  {
    for (size_t j = 0; j < seqs[i]->size; j++)
    {
      std::cout << seqs[i]->nums[j] << " ";
    }
    std::cout << "\n";
  }
}