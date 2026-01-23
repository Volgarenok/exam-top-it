#include <iostream>
#include <fstream>
#include <cstring>

namespace krivoshapov
{
}

int main(int argc, char *argv[])
{
  if (argc < 3)
  {
    std::cerr << "Usage: " << argv[0] << " trait output input1 ..." << std::endl;
    return 4;
  }

  const char *trait = argv[1];
  const char *outFileName = argv[2];

  std::ofstream outFile(outFileName);
  if (!outFile.is_open())
  {
    std::cerr << "Error: cannot open output file" << std::endl;
    return 11;
  }

  std::cout << "Output file opened successfully" << std::endl;
  outFile.close();
  return 0;
}
