#include <iostream>

struct Sequence
{
  int *data;
  std::size_t length;
};

bool readSequence(Sequence &sequence)
{
  std::size_t length = 0;

  if (!(std::cin >> length)) {
    return false;
  }

  sequence.length = length;
  sequence.data = nullptr;

  if (length == 0) {
    return true;
  }

  sequence.data = new int[length];

  return true;
}

int main(int argc, char *argv[])
{
  if (argc != 2) {
    std::cerr << "Invalid command line arguments\n";
    return 4;
  }
}

