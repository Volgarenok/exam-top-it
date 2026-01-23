#include <sequence.hpp>




int main(int argc, char* argv[])
{
  if (argc != 2) {
    std::cerr << "Invalid arguments\n";
    return 4;
  }

  const char* trait = argv[1];

  bool supported = strcmp(trait, "size") == 0 || strcmp(trait, "positive") == 0 ||
                   strcmp(trait, "maxln") == 0 || strcmp(trait, "empty") == 0;

  if (!supported) {
    std::cerr << "<NOT SUPPORT>\n";
    return 5;
  }

  zubarev::Sequence* sequences = nullptr;
  size_t seqCount = 0;
  bool anyInput = false;
  int n;

  while (std::cin >> n) {
    anyInput = true;

    if (n < 0) {
      std::cerr << "Invalid size\n";
      zubarev::freeSequences(sequences, seqCount);
      return 2;
    }

    int* data = nullptr;
    if (n > 0) {
      try {
        data = new int[n];
      } catch (const std::bad_alloc&) {
        std::cerr << "Memory error\n";
        zubarev::freeSequences(sequences, seqCount);
        return 1;
      }

      for (int i = 0; i < n; ++i) {
        if (!(std::cin >> data[i])) {
          delete[] data;
          zubarev::freeSequences(sequences, seqCount);
          if (std::cin.eof()) {
            std::cerr << "Not enough elements\n";
            return 7;
          } else {
            std::cerr << "Invalid number\n";
            return 2;
          }
        }
      }
    }

    zubarev::Sequence* tmp = nullptr;
    try {
      tmp = new zubarev::Sequence[seqCount + 1];
    } catch (const std::bad_alloc&) {
      delete[] data;
      zubarev::freeSequences(sequences, seqCount);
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
    zubarev::freeSequences(sequences, seqCount);
    std::cerr << "No elements\n";
    return 3;
  }

  if (strcmp(trait, "size") == 0) {
    std::cout << zubarev::calcSize(sequences, seqCount) << "\n";
  } else if (strcmp(trait, "positive") == 0) {
    std::cout << zubarev::countPositive(sequences, seqCount) << "\n";
  } else if (strcmp(trait, "maxln") == 0) {
    std::cout << zubarev::calcMaxLen(sequences, seqCount) << "\n";
  } else if (strcmp(trait, "empty") == 0) {
    std::cout << zubarev::countEmpty(sequences, seqCount) << "\n";
  }

  zubarev::freeSequences(sequences, seqCount);
  return 0;
}
