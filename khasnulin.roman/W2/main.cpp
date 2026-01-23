#include <cstring>
#include <fstream>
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

  void printSeqs(std::ostream &out, seq **seqs, size_t size);

  int readFromFile(std::istream &in, seq ***seqs, size_t &seqsSize);

  using func = void (*)(std::ostream &out, seq **seqs, size_t size);

  void size(std::ostream &out, seq **seqs, size_t size);
  void median(std::ostream &out, seq **seqs, size_t size);
  void maxseq(std::ostream &out, seq **seqs, size_t size);
  void maxln(std::ostream &out, seq **seqs, size_t size);
  void minln(std::ostream &out, seq **seqs, size_t size);
  void minseq(std::ostream &out, seq **seqs, size_t size);
}

int main(int argc, char **argv)
{
  using namespace khasnulin;
  size_t cmd_size = 16;
  const char *cmds[] = {"size",     "median",   "maxln",    "maxseq", "minln",        "minseq",
                        "negative", "positive", "medianln", "empty",  "sum-negative", "sum-positive ",
                        "average",  "sigma",    "dobsov",   "all"};
  const size_t all_cmds_i = 15;
  const func commands_funcs[] = {size, median, maxseq, maxln, minln, minseq, size, size,
                                 size, size,   size,   size,  size,  size,   size, size};
  if (argc < 4)
  {
    std::cerr << "incorrect args number, must be more than 2 arguments\n";
    return 4;
  }

  int cmd_i = findCmd(cmds, cmd_size, argv[1]);

  std::ofstream output(argv[2]);

  seq **seqs = nullptr;
  size_t seqsSize = 0;
  try
  {
    size_t code;
    for (int i = 3; i < argc; i++)
    {
      std::ifstream input(argv[i]);
      if (input.is_open())
      {
        code = readFromFile(input, &seqs, seqsSize);
      }
      else
      {
        code = 11;
        std::cerr << "can't open file " << argv[i] << "\n";
      }
      if (code != 0)
      {
        printSeqs(output, seqs, seqsSize);
        printSeqs(std::cout, seqs, seqsSize);
        clearSeqs(seqs, seqsSize);
        return code;
      }
    }
    printSeqs(output, seqs, seqsSize);
    printSeqs(std::cout, seqs, seqsSize);

    if (cmd_i == -1)
    {
      std::cerr << "<command not support>\n";
      clearSeqs(seqs, seqsSize);
      return 5;
    }
    if (cmd_i != all_cmds_i)
    {
      commands_funcs[cmd_i](std::cout, seqs, seqsSize);
      std::cout << "\n";
    }
    else
    {
      for (size_t i = 0; i < all_cmds_i; i++)
      {
        commands_funcs[i](std::cout, seqs, seqsSize);
        std::cout << "\n";
      }
    }
  }
  catch (...)
  {
    std::cerr << "error in memory allocation\n";
    clearSeqs(seqs, seqsSize);
    return 1;
  }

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

void khasnulin::printSeqs(std::ostream &out, seq **seqs, size_t size)
{
  for (size_t i = 0; i < size; i++)
  {
    out << seqs[i]->size << " ";
    for (size_t j = 0; j < seqs[i]->size; j++)
    {
      out << seqs[i]->nums[j] << " ";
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
void khasnulin::size(std::ostream &out, seq **seqs, size_t size)
{
  size_t total = 0;
  for (size_t i = 0; i < size; ++i)
  {
    total += seqs[i]->size;
  }
  out << total;
}

void khasnulin::median(std::ostream &out, seq **seqs, size_t size)
{
  size_t total = 0;
  for (size_t i = 0; i < size; ++i)
  {
    total += seqs[i]->size;
  }

  if (total == 0)
  {
    out << "0.0";
    return;
  }

  int *all = new int[total];

  size_t idx = 0;
  for (size_t i = 0; i < size; ++i)
  {
    for (size_t j = 0; j < seqs[i]->size; ++j)
    {
      all[idx++] = seqs[i]->nums[j];
    }
  }

  for (size_t i = 0; i < total - 1; ++i)
  {
    for (size_t j = 0; j < total - 1 - i; ++j)
    {
      if (all[j] > all[j + 1])
      {
        int tmp = all[j];
        all[j] = all[j + 1];
        all[j + 1] = tmp;
      }
    }
  }

  double med;
  if (total % 2 == 0)
  {
    size_t mid1 = total / 2 - 1;
    size_t mid2 = total / 2;
    med = (double(all[mid1]) + double(all[mid2])) / 2.0;
  }
  else
  {
    med = double(all[total / 2]);
  }

  out << med;

  delete[] all;
}

void khasnulin::maxln(std::ostream &out, seq **seqs, size_t size)
{
  if (size == 0)
  {
    out << "0";
    return;
  }

  size_t max_len = seqs[0]->size;
  for (size_t i = 1; i < size; ++i)
  {
    if (seqs[i]->size > max_len)
    {
      max_len = seqs[i]->size;
    }
  }
  out << max_len;
}

void khasnulin::maxseq(std::ostream &out, seq **seqs, size_t size)
{
  if (size == 0)
  {
    out << "0";
    return;
  }

  seq *longest = seqs[0];
  for (size_t i = 1; i < size; ++i)
  {
    if (seqs[i]->size > longest->size)
    {
      longest = seqs[i];
    }
  }

  out << longest->size;
  for (size_t i = 0; i < longest->size; ++i)
  {
    out << ' ' << longest->nums[i];
  }
}

void khasnulin::minln(std::ostream &out, seq **seqs, size_t size)
{
  if (size == 0)
  {
    out << "0";
    return;
  }

  size_t min_len = seqs[0]->size;
  for (size_t i = 1; i < size; ++i)
  {
    if (seqs[i]->size < min_len)
    {
      min_len = seqs[i]->size;
    }
  }
  out << min_len;
}

void khasnulin::minseq(std::ostream &out, seq **seqs, size_t size)
{
  if (size == 0)
  {
    out << "0";
    return;
  }

  seq *shortest = seqs[0];
  for (size_t i = 1; i < size; ++i)
  {
    if (seqs[i]->size < shortest->size)
    {
      shortest = seqs[i];
    }
  }

  out << shortest->size;
  for (size_t i = 0; i < shortest->size; ++i)
  {
    out << ' ' << shortest->nums[i];
  }
}
