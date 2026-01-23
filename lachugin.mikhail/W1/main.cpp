#include <iostream>

struct Sequence
{
  int *data;
  std::size_t length;
};

bool readSequence(Sequence &sequence);

int main(int argc, char *argv[])
{
  if (argc != 2) {
    std::cerr << "Invalid command line arguments\n";
    return 4;
  }
}

