#include <cstring>
#include <fstream>
#include <iostream>

#include "w2.hpp"

int main(int argc, char **argv)
{
  using namespace khasnulin;
  size_t cmd_size = 16;
  const char *cmds[] = {"size",     "median",   "maxln",    "maxseq", "minln",        "minseq",
                        "negative", "positive", "medianln", "empty",  "sum-negative", "sum-positive ",
                        "average",  "sigma",    "dobsov",   "all"};
  const size_t all_cmds_i = 15;
  const func commands_funcs[] = {size,     median,   maxseq,   maxln, minln,        minseq,
                                 negative, positive, medianln, empty, sum_negative, sum_positive,
                                 average,  dobsov,   size,     size};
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
        clearSeqs(seqs, seqsSize);
        return code;
      }
    }
    printSeqs(output, seqs, seqsSize);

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
