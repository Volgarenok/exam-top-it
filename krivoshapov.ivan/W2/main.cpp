#include <iostream>
#include <fstream>
#include <cstring>

namespace krivoshapov
{
  struct Sequence
  {
    int size;
    int *data;
  };

  Sequence readSequence(std::istream &input)
  {
    Sequence seq;
    seq.size = 0;
    seq.data = nullptr;

    int n;
    if (!(input >> n))
    {
      seq.size = -1; // EOF
      return seq;
    }

    if (n < 0)
    {
      seq.size = -2; // Отрицательный размер
      return seq;
    }

    if (n == 0)
    {
      seq.size = 0;
      return seq;
    }

    seq.size = n;
    seq.data = new int[n];
    for (int i = 0; i < n; ++i)
    {
      input >> seq.data[i];
    }

    return seq;
  }

  void writeSequence(std::ostream &output, const Sequence &seq)
  {
    if (seq.size <= 0)
    {
      output << 0 << '\n';
      return;
    }

    output << seq.size;
    for (int i = 0; i < seq.size; ++i)
    {
      output << ' ' << seq.data[i];
    }
    output << '\n';
  }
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

  if (argc > 3)
  {
    const char *inFileName = argv[3];
    std::ifstream inFile(inFileName);
    if (!inFile.is_open())
    {
      std::cerr << "Error: cannot open input file" << std::endl;
      return 11;
    }

    krivoshapov::Sequence seq = krivoshapov::readSequence(inFile);
    krivoshapov::writeSequence(outFile, seq);
    delete[] seq.data;

    inFile.close();
  }

  outFile.close();
  return 0;
}
