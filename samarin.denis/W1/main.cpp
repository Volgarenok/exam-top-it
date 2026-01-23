#include <iostream>
#include <cstring>
#include <algorithm>
#include <cmath>
#include <new>

namespace samarin
{

const int ERR_MEMORY = 1;
const int ERR_BAD_NUM = 2;
const int ERR_ONLY_EMPTY = 3;
const int ERR_ARGS = 4;
const int ERR_BAD_TRAIT = 5;
const int ERR_EMPTY_INPUT = 6;
const int ERR_INCOMPLETE = 7;

struct SequencesData
{
  int **data;
  int *sizes;
  int count;
};

void exitWithError(int code);
SequencesData readAllSequences();
void freeSequences(SequencesData data);
int getSumPositive(const SequencesData& data);
void checkOnlyEmpty(const SequencesData& data);
void printSequenceInfo(const SequencesData& data, bool findMax);

}

int main(int argc, char *argv[])
{
  using namespace samarin;

  if (argc != 2) {
    std::cerr << "Error: Invalid command line arguments" << std::endl;
    return ERR_ARGS;
  }

  const char *trait = argv[1];

  SequencesData data = readAllSequences();
  checkOnlyEmpty(data);

  bool is_supported = (strcmp(trait, "size") == 0 ||
                       strcmp(trait, "median") == 0 ||
                       strcmp(trait, "maxln") == 0 ||
                       strcmp(trait, "maxseq") == 0 ||
                       strcmp(trait, "minln") == 0 ||
                       strcmp(trait, "minseq") == 0 ||
                       strcmp(trait, "negative") == 0 ||
                       strcmp(trait, "positive") == 0 ||
                       strcmp(trait, "medianln") == 0 ||
                       strcmp(trait, "empty") == 0 ||
                       strcmp(trait, "sum-negative") == 0 ||
                       strcmp(trait, "sum-positive") == 0 ||
                       strcmp(trait, "average") == 0 ||
                       strcmp(trait, "sigma") == 0 ||
                       strcmp(trait, "dobsov") == 0 ||
                       strcmp(trait, "all") == 0);

  if (!is_supported) {
    std::cerr << "Error: Trait not supported" << std::endl;
    freeSequences(data);
    return ERR_BAD_TRAIT;
  }


  int totalSize = 0;
  int negCount = 0;
  int posCount = 0;
  long long sumNeg = 0;
  long long sumPos = 0;
  long long sumAll = 0;
  int emptyCount = 0;
  int dobsovCount = 0;
  int maxLen = 0;
  int minLen = (data.count > 0) ? data.sizes[0] : 0;

  for (int i = 0; i < data.count; ++i) {
    int len = data.sizes[i];
    totalSize += len;
    if (len > maxLen) maxLen = len;
    if (data.count > 0 && len < minLen) minLen = len;
    if (len == 0) emptyCount++;

    long long seqSum = 0;
    for (int j = 0; j < len; ++j) {
      int val = data.data[i][j];
      if (val < 0) {
        negCount++;
        sumNeg += val;
      } else if (val > 0) {
        posCount++;
        sumPos += val;
      }
      sumAll += val;
      seqSum += val;
    }
    if (seqSum < 61) dobsovCount++;
  }

  int *flatArray = nullptr;
  bool needFlat = (strcmp(trait, "median") == 0 || strcmp(trait, "average") == 0 ||
                   strcmp(trait, "sigma") == 0 || strcmp(trait, "all") == 0);

  if (needFlat && totalSize > 0) {
    flatArray = new (std::nothrow) int[totalSize];
    if (!flatArray) {
      freeSequences(data);
      exitWithError(ERR_MEMORY);
    }

    int k = 0;
    for (int i = 0; i < data.count; ++i) {
      for (int j = 0; j < data.sizes[i]; ++j) {
        flatArray[k++] = data.data[i][j];
      }
    }
  }

  if (strcmp(trait, "size") == 0) {
    std::cout << totalSize << "\n";
  }
  else if (strcmp(trait, "negative") == 0) {
    std::cout << negCount << "\n";
  }
  else if (strcmp(trait, "positive") == 0) {
    std::cout << posCount << "\n";
  }
  else if (strcmp(trait, "maxln") == 0) {
    std::cout << maxLen << "\n";
  }
  else if (strcmp(trait, "minln") == 0) {
    std::cout << minLen << "\n";
  }
  else if (strcmp(trait, "empty") == 0) {
    std::cout << emptyCount << "\n";
  }
  else if (strcmp(trait, "sum-negative") == 0) {
    std::cout << sumNeg << "\n";
  }
  else if (strcmp(trait, "sum-positive") == 0) {
    std::cout << sumPos << "\n";
  }
  else if (strcmp(trait, "dobsov") == 0) {
    std::cout << dobsovCount << "\n";
  }
  else if (strcmp(trait, "median") == 0) {
    if (totalSize > 0) {
      std::sort(flatArray, flatArray + totalSize);
      double median = (totalSize % 2 == 1) ?
        flatArray[totalSize / 2] :
        (flatArray[totalSize / 2 - 1] + flatArray[totalSize / 2]) / 2.0;
      std::cout << median << "\n";
    } else {
      std::cout << "0\n";
    }
  }
  else if (strcmp(trait, "medianln") == 0) {
    if (data.count > 0) {
      int *sortedSizes = new (std::nothrow) int[data.count];
      if (!sortedSizes) {
        freeSequences(data);
        delete[] flatArray;
        exitWithError(ERR_MEMORY);
      }
      for (int i = 0; i < data.count; ++i) sortedSizes[i] = data.sizes[i];
      std::sort(sortedSizes, sortedSizes + data.count);
      double medianLn = (data.count % 2 == 1) ?
        sortedSizes[data.count / 2] :
        (sortedSizes[data.count / 2 - 1] + sortedSizes[data.count / 2]) / 2.0;
      std::cout << medianLn << "\n";
      delete[] sortedSizes;
    } else {
      std::cout << "0\n";
    }
  }
  else if (strcmp(trait, "average") == 0) {
    std::cout << (double)sumAll / totalSize << "\n";
  }
  else if (strcmp(trait, "sigma") == 0) {
    if (totalSize > 0) {
      double avg = (double)sumAll / totalSize;
      double sqDiffSum = 0;
      for (int i = 0; i < totalSize; ++i) {
        double diff = flatArray[i] - avg;
        sqDiffSum += diff * diff;
      }
      std::cout << std::sqrt(sqDiffSum / totalSize) << "\n";
    } else {
      std::cout << "0\n";
    }
  }
  else if (strcmp(trait, "maxseq") == 0) {
    printSequenceInfo(data, true);
  }
  else if (strcmp(trait, "minseq") == 0) {
    printSequenceInfo(data, false);
  }
  else if (strcmp(trait, "all") == 0) {
    std::cout << "size " << totalSize << "\n";
    std::cout << "negative " << negCount << "\n";
    std::cout << "positive " << posCount << "\n";
    std::cout << "maxln " << maxLen << "\n";
    std::cout << "minln " << minLen << "\n";
    std::cout << "empty " << emptyCount << "\n";
    std::cout << "sum-negative " << sumNeg << "\n";
    std::cout << "sum-positive " << sumPos << "\n";
    std::cout << "dobsov " << dobsovCount << "\n";

    if (totalSize > 0) {
      std::sort(flatArray, flatArray + totalSize);
      double median = (totalSize % 2 == 1) ?
        flatArray[totalSize / 2] :
        (flatArray[totalSize / 2 - 1] + flatArray[totalSize / 2]) / 2.0;
      std::cout << "median " << median << "\n";
    } else {
      std::cout << "median 0\n";
    }

    if (data.count > 0) {
      int *sortedSizes = new (std::nothrow) int[data.count];
      if (!sortedSizes) {
        freeSequences(data);
        delete[] flatArray;
        exitWithError(ERR_MEMORY);
      }
      for (int i = 0; i < data.count; ++i) sortedSizes[i] = data.sizes[i];
      std::sort(sortedSizes, sortedSizes + data.count);
      double medianLn = (data.count % 2 == 1) ?
        sortedSizes[data.count / 2] :
        (sortedSizes[data.count / 2 - 1] + sortedSizes[data.count / 2]) / 2.0;
      std::cout << "medianln " << medianLn << "\n";
      delete[] sortedSizes;
    }

    std::cout << "average " << (double)sumAll / totalSize << "\n";

    if (totalSize > 0) {
      double avg = (double)sumAll / totalSize;
      double sqDiffSum = 0;
      for (int i = 0; i < totalSize; ++i) {
        double diff = flatArray[i] - avg;
        sqDiffSum += diff * diff;
      }
      std::cout << "sigma " << std::sqrt(sqDiffSum / totalSize) << "\n";
    } else {
      std::cout << "sigma 0\n";
    }

    std::cout << "maxseq ";
    printSequenceInfo(data, true);
    std::cout << "minseq ";
    printSequenceInfo(data, false);
  }

  if (flatArray) delete[] flatArray;

  freeSequences(data);
  return 0;
}

namespace samarin
{

void exitWithError(int code)
{
  const char *msg = nullptr;
  switch (code) {
  case ERR_MEMORY:
    msg = "Error: Failed to allocate memory";
    break;
  case ERR_BAD_NUM:
    msg = "Error: Failed to recognize number";
    break;
  case ERR_ONLY_EMPTY:
    msg = "Error: No elements (only empty sequences)";
    break;
  case ERR_ARGS:
    msg = "Error: Invalid command line arguments";
    break;
  case ERR_BAD_TRAIT:
    msg = "Error: Trait not supported";
    break;
  case ERR_EMPTY_INPUT:
    msg = "Error: Empty input";
    break;
  case ERR_INCOMPLETE:
    msg = "Error: Incomplete sequence (not enough elements)";
    break;
  }
  if (msg) {
    std::cerr << msg << std::endl;
  }
  exit(code);
}

SequencesData readAllSequences()
{
  int capacity = 0;
  int count = 0;
  int **sequences = nullptr;
  int *sizes = nullptr;

  bool read_anything = false;

  while (true) {
    int n;
    std::cin >> n;

    if (std::cin.fail()) {
      if (std::cin.eof()) {
        if (!read_anything) {
          exitWithError(ERR_EMPTY_INPUT);
        } else {
          break;
        }
      } else {
        exitWithError(ERR_BAD_NUM);
      }
    }
    read_anything = true;

    if (n < 0) {
      exitWithError(ERR_BAD_NUM);
    }

    if (count == capacity) {
      int new_capacity = (capacity == 0) ? 1 : capacity * 2;
      int **new_sequences = new (std::nothrow) int *[new_capacity];
      int *new_sizes = new (std::nothrow) int[new_capacity];
      if (!new_sequences || !new_sizes) {
        delete[] sequences;
        delete[] sizes;
        delete[] new_sequences;
        delete[] new_sizes;
        exitWithError(ERR_MEMORY);
      }

      for (int i = 0; i < count; ++i) {
        new_sequences[i] = sequences[i];
        new_sizes[i] = sizes[i];
      }

      delete[] sequences;
      delete[] sizes;

      sequences = new_sequences;
      sizes = new_sizes;
      capacity = new_capacity;
    }

    int *current_sequence = new (std::nothrow) int[n];
    if (n > 0 && !current_sequence) {
      exitWithError(ERR_MEMORY);
    }

    // Чтение элементов
    for (int i = 0; i < n; ++i) {
      std::cin >> current_sequence[i];
      if (std::cin.fail()) {
        delete[] current_sequence;
        if (std::cin.eof()) {
          exitWithError(ERR_INCOMPLETE);
        } else {
          exitWithError(ERR_BAD_NUM);
        }
      }
    }

    sequences[count] = current_sequence;
    sizes[count] = n;
    ++count;
  }

  SequencesData result;
  result.data = sequences;
  result.sizes = sizes;
  result.count = count;
  return result;
}

void freeSequences(SequencesData data)
{
  if (data.data) {
    for (int i = 0; i < data.count; ++i) {
      delete[] data.data[i];
    }
    delete[] data.data;
  }
  if (data.sizes) {
    delete[] data.sizes;
  }
}

int getSumPositive(const SequencesData& data)
{
  int sum = 0;
  for (int i = 0; i < data.count; ++i) {
    for (int j = 0; j < data.sizes[i]; ++j) {
      if (data.data[i][j] > 0) {
        sum += data.data[i][j];
      }
    }
  }
  return sum;
}

void checkOnlyEmpty(const SequencesData& data)
{
  if (data.count > 0) {
    bool has_elements = false;
    for (int i = 0; i < data.count; ++i) {
      if (data.sizes[i] > 0) {
        has_elements = true;
        break;
      }
    }
    if (!has_elements) {
      exitWithError(ERR_ONLY_EMPTY);
    }
  }
}

void printSequenceInfo(const SequencesData& data, bool findMax)
{
  if (data.count == 0)
  {
    return;
  }
  int targetIdx = 0;
  for (int i = 1; i < data.count; ++i) {
    bool cond = findMax ? (data.sizes[i] > data.sizes[targetIdx]) : (data.sizes[i] < data.sizes[targetIdx]);
    if (cond) targetIdx = i;
  }
  std::cout << data.sizes[targetIdx];
  for (int j = 0; j < data.sizes[targetIdx]; ++j) {
    std::cout << " " << data.data[targetIdx][j];
  }
  std::cout << "\n";
}
}
