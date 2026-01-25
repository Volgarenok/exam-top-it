#include <iostream>
#include <fstream>
#include "../common/allMethods.hpp"

int main(int argc, char* args[])
{
  if (argc < 4) {
    return 4;
  }

  const char* trait = args[1];
  const char* outputFilename = args[2];

  size_t countCommands = 16;
  const char* parametrs[] = {
    "size", "median", "maxln", "maxseq", "minln", "minseq", "negative", "positive", "medianln",
    "empty", "sum-negative", "sum-positive", "average", "sigma", "dobsov", "all"
  };

  int matched = kuznetsov::match(parametrs, trait, countCommands);

  std::ofstream outputFile(outputFilename);
  if (!outputFile.is_open()) {
    return 11;
  }

  if (matched == -1) {
    outputFile.close();
    return 5;
  }

  int** allSequences = nullptr;
  size_t* allLengths = nullptr;
  size_t totalSequences = 0;

  bool hasEmptySequence = false;
  bool allSequencesEmpty = true;
  bool fileOpenError = false;
  bool incompleteSequence = false;

  for (int fileIndex = 3; fileIndex < argc; ++fileIndex) {
    std::ifstream inputFile(args[fileIndex]);
    if (!inputFile.is_open()) {
      fileOpenError = true;
      continue;
    }

    if (inputFile.peek() == EOF) {
      hasEmptySequence = true;
      inputFile.close();
      continue;
    }

    while (inputFile.peek() != EOF) {
      size_t len = 0;
      inputFile >> len;

      if (inputFile.fail()) {
        if (inputFile.eof()) {
          break;
        }
        inputFile.close();
        outputFile.close();
        kuznetsov::deleting(allSequences, totalSequences);
        delete[] allLengths;
        return 2;
      }

      int* sequence = new int[len];
      size_t readCount = 0;
      bool sequenceComplete = true;

      for (size_t j = 0; j < len; ++j) {
        if (inputFile.peek() == EOF) {
          sequenceComplete = false;
          incompleteSequence = true;
          break;
        }

        int value;
        inputFile >> value;

        if (inputFile.fail() && !inputFile.eof()) {
          delete[] sequence;
          inputFile.close();
          outputFile.close();
          kuznetsov::deleting(allSequences, totalSequences);
          delete[] allLengths;
          return 2;
        }

        if (inputFile.eof() && j < len) {
          sequenceComplete = false;
          incompleteSequence = true;
          break;
        }

        sequence[readCount++] = value;
      }

      if (len == 0) {
        hasEmptySequence = true;
      } else if (readCount > 0) {
        allSequencesEmpty = false;
      }

      if (readCount > 0) {
        for (size_t j = 0; j < readCount; ++j) {
          if (j > 0) outputFile << " ";
          outputFile << sequence[j];
        }
      }
      outputFile << "\n";

      if (sequenceComplete && len > 0) {
        try {
          kuznetsov::append(&allSequences, &sequence, totalSequences);
          kuznetsov::append(&allLengths, len, totalSequences);
          totalSequences++;
        } catch (const std::bad_alloc&) {
          delete[] sequence;
          inputFile.close();
          outputFile.close();
          kuznetsov::deleting(allSequences, totalSequences);
          delete[] allLengths;
          return 1;
        }
      } else {
        delete[] sequence;
      }
    }

    if (inputFile.eof() && inputFile.fail()) {
      inputFile.clear();
    }
    inputFile.close();
  }

  outputFile.close();

  if (fileOpenError) {
    kuznetsov::deleting(allSequences, totalSequences);
    delete[] allLengths;
    return 11;
  }

  if (hasEmptySequence && allSequencesEmpty) {
    kuznetsov::deleting(allSequences, totalSequences);
    delete[] allLengths;
    return 3;
  }

  if (incompleteSequence) {
    kuznetsov::deleting(allSequences, totalSequences);
    delete[] allLengths;
    return 13;
  }

  using processFunc = void(*)(const int* const* seqs, const size_t* lens, size_t count, std::ostream& out);
  namespace kuz = kuznetsov;
  processFunc funcs[]{
    kuz::size, kuz::median, kuz::maxln, kuz::maxseq, kuz::minln, kuz::minseq,
    kuz::negative, kuz::positive, kuz::medianln, kuz::empty, kuz::sumNegative,
    kuz::sumPositive, kuz::average, kuz::sigma, kuz::dobsov
  };

  if (matched != 15) {
    funcs[matched](allSequences, allLengths, totalSequences, std::cout);
  } else {
    for (size_t i = 0; i < countCommands - 1; ++i) {
      funcs[i](allSequences, allLengths, totalSequences, std::cout);
    }
  }

  kuznetsov::deleting(allSequences, totalSequences);
  delete[] allLengths;

  return 0;
}



