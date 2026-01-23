#include <iostream>
#include <cstring>

struct Sequence
{
  int* data;
  size_t size;
};

void freeSequences(Sequence* seqs, size_t count)
{
  for (size_t i = 0; i < count; ++i) {
    delete[] seqs[i].data;
  }
  delete[] seqs;
}

int main(int argc, char* argv[])
{

  if (argc != 2) {
    std::cerr << "Invalid arguments\n";
    return 4;
  }

  const char* trait = argv[1];

  bool supported = strcmp(trait, "size") == 0 || strcmp(trait, "positive") == 0 ||
                   strcmp(trait, "negative") == 0 || strcmp(trait, "empty") == 0;

  if (!supported) {
    std::cout << "<NOT SUPPORT>\n";
    return 5;
  }

  Sequence* sequences = nullptr;
  size_t seqCount = 0;
  bool anyInput = false;

  while (true) {
    int n;
    if (!(std::cin >> n)) {
      if (std::cin.eof()) {
        break;
      }
      std::cerr << "Invalid number\n";
      freeSequences(sequences, seqCount);
      return 2;
    }

    anyInput = true;

    if (n < 0) {
      std::cerr << "Invalid size\n";
      freeSequences(sequences, seqCount);
      return 2;
    }

    int* data = nullptr;
    if (n > 0) {
      try {
        data = new int[n];
      } catch (const std::bad_alloc&) {
        std::cerr << "Memory error\n";
        delete[] data;
        freeSequences(sequences, seqCount);
        return 1;
      }
    }

    for (int i = 0; i < n; ++i) {
      if (!(std::cin >> data[i])) {
        if (std::cin.eof()) {
          std::cerr << "Not enough elements\n";
          delete[] data;
          freeSequences(sequences, seqCount);
          return 7;
        } else {
          std::cerr << "Invalid number\n";
          delete[] data;
          freeSequences(sequences, seqCount);
          return 2;
        }
      }
    }

    Sequence* tmp = nullptr;
    try {
      tmp = new Sequence[seqCount + 1];
    } catch (const std::bad_alloc&) {
      delete[] data;
      freeSequences(sequences, seqCount);
      return 1;
    }

    for (size_t i = 0; i < seqCount; ++i) {
      tmp[i] = sequences[i];
    }

    tmp[seqCount].data = data;
    tmp[seqCount].size = n;

    delete[] sequences;
    sequences = tmp;
    ++seqCount;
  }
  if (!anyInput) {
    std::cerr << "Empty input\n";
    return 6;
  }

  bool hasElements = false;
  for (size_t i = 0; i < seqCount; ++i) {
    if (sequences[i].size > 0) {
      hasElements = true;
      break;
    }
  }

  if (!hasElements) {
    freeSequences(sequences, seqCount);
    std::cerr << "No elements\n";
    return 3;
  }
}
