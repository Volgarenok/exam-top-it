#include <cstring>
#include <iostream>

namespace khasnulin
{
  int findCmd(const char **cmds, size_t size, char *curr_cmd);
}

int main(int argc, char **argv)
{
  size_t size = 16;
  const char *cmds[] = {"size",     "median",   "maxln",    "maxseq", "minln",        "minseq",
                        "negative", "positive", "medianln", "empty",  "sum-negative", "sum-positive ",
                        "average",  "sigma",    "dobsov",   "all"};
  if (argc != 2)
  {
    std::cerr << "incorrect args number, must be 1 argument\n";
    return 4;
  }
  int cmd_i = khasnulin::findCmd(cmds, size, argv[1]);
  if (cmd_i)
  {
    std::cerr << "unknown arg command\n";
    return 5;
  }
  int n = 0;

  int curr_num;
  int i;
  while (!std::cin.eof())
  {
    if (std::cin >> n && n > 0)
    {
      for (i = 0; i < n; i++)
      {
        if (!std::cin.eof() && std::cin >> curr_num)
        {
        }
        else if (!std::cin.eof())
        {
          std::cerr << "subsequence must consists only of numbers\n";
          return 2;
        }
        else
        {
          std::cerr << "read end of file but expected sequence elements\n";
          return 7;
        }
      }
    }
    else if (!std::cin.fail())
    {
      std::cerr << "count of numbers must be a positive number\n";
      return 2;
    }
    else if (!std::cin.eof())
    {
      std::cerr << "cant read count of numbers\n";
      return 2;
    }
  }
  if (!n)
  {
    std::cerr << "empty input\n";
    return 6;
  }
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
