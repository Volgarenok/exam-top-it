#include <iostream>
#include <cstring>
#include <algorithm>
#include <fstream>

namespace zubarev
{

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

  size_t calcSize(const Sequence* seqs, size_t seqCount)
  {
    size_t count = 0;
    for (size_t i = 0; i < seqCount; ++i) {
      count += seqs[i].size;
    }
    return count;
  }

  size_t countPositive(const Sequence* seqs, size_t seqCount)
  {
    size_t countOfPos = 0;
    for (size_t i = 0; i < seqCount; ++i) {
      for (size_t j = 0; j < seqs[i].size; ++j) {
        if (seqs[i].data[j] > 0) {
          countOfPos++;
        }
      }
    }
    return countOfPos;
  }

  size_t calcMaxLen(const Sequence* seqs, size_t seqCount)
  {
    if (seqCount == 0)
      return 0;
    size_t maxlen = seqs[0].size;
    for (size_t i = 1; i < seqCount; ++i) {
      maxlen = std::max(maxlen, seqs[i].size);
    }
    return maxlen;
  }

  size_t countEmpty(const Sequence* seqs, size_t seqCount)
  {
    size_t countOfEm = 0;
    for (size_t i = 0; i < seqCount; ++i) {
      if (seqs[i].size == 0) {
        countOfEm++;
      }
    }
    return countOfEm;
  }

}

int main(int argc, char* argv[])
{
  if (argc < 4) {
    std::cerr << "Invalid arguments\n";
    return 4;
  }

  const char* trait = argv[1];
  bool supported = strcmp(trait, "size") == 0 || strcmp(trait, "positive") == 0 ||
                   strcmp(trait, "maxln") == 0 || strcmp(trait, "empty") == 0;
  const char* outputFile = argv[2];

  bool anyEmptyFile = false;
  bool incompleteSequence = false;

  zubarev::Sequence* sequences = nullptr;
  size_t seqCount = 0;

  for (int f = 3; f < argc; ++f) {
    std::ifstream in(argv[f]);
    if (!in) {
      std::cerr << "Cannot open file: " << argv[f] << "\n";
      zubarev::freeSequences(sequences, seqCount);
      return 11;
    }

    bool fileEmpty = true;
    int n;
    while (in >> n) {
      fileEmpty = false;

      if (n < 0) {
        std::cerr << "Invalid size in file: " << argv[f] << "\n";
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
          if (!(in >> data[i])) {
            delete[] data;
            zubarev::freeSequences(sequences, seqCount);
            incompleteSequence = true;
            break;
          }
        }
      }
      if (incompleteSequence)
        break;

      zubarev::Sequence* tmp = nullptr;
      try {
        tmp = new zubarev::Sequence[seqCount + 1];
      } catch (const std::bad_alloc&) {
        delete[] data; // обязательно очистить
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

    if (incompleteSequence) {
      std::cerr << "Incomplete sequence in file: " << argv[f] << "\n";
      zubarev::freeSequences(sequences, seqCount);
      return 13;
    }

    if (fileEmpty) {
      anyEmptyFile = true;
    }
  }

  if (anyEmptyFile) {
    zubarev::freeSequences(sequences, seqCount);
    return 12;
  }

  std::ofstream out(outputFile);
  if (!out) {
    std::cerr << "Cannot open output file: " << outputFile << "\n";
    zubarev::freeSequences(sequences, seqCount);
    return 11;
  }

  for (size_t i = 0; i < seqCount; ++i) {
    for (size_t j = 0; j < sequences[i].size; ++j) {
      if (j > 0)
        out << " ";
      out << sequences[i].data[j];
    }
    out << "\n";
  }

  if (!supported) {
    std::cerr << "<NOT SUPPORT>\n";
  } else {

    if (strcmp(trait, "size") == 0) {
      std::cout << zubarev::calcSize(sequences, seqCount) << "\n";
    }

    else if (strcmp(trait, "positive") == 0) {
      std::cout << zubarev::countPositive(sequences, seqCount) << "\n";
    }

    else if (strcmp(trait, "maxln") == 0) {
      std::cout << zubarev::calcMaxLen(sequences, seqCount) << "\n";
    }

    else if (strcmp(trait, "empty") == 0) {
      std::cout << zubarev::countEmpty(sequences, seqCount) << "\n";
    }
  }

  zubarev::freeSequences(sequences, seqCount);
  return 0;
}
