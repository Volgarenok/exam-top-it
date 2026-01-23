#ifndef UTILS_HPP
#define UTILS_HPP

#include "seq.hpp"
#include <iosfwd>

namespace khasnulin
{

  int findCmd(const char **cmds, size_t size, char *curr_cmd);

  void printSeqs(std::ostream &out, seq **seqs, size_t size);

  int readFromFile(std::istream &in, seq ***seqs, size_t &seqsSize);

}

#endif
