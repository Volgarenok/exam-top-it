#include <iostream>

namespace nabieva
{
  struct Sequence {
    int* data;
    size_t size;
  };

  struct Sequences {
    Sequence* sequences;
    size_t count;
    size_t totalElements;
  };

  Sequence createSequence(size_t seqSize) {
    Sequence seq;
    seq.data = new int[seqSize];
    seq.size = seqSize;
    return seq;
  }

  Sequences createSequences() {
    Sequences seqs;
    seqs.sequences = nullptr;
    seqs.count = 0;
    seqs.totalElements = 0;
    return seqs;
  }
  bool addSequence(Sequences& seqs, const Sequence& seq)
  {
    Sequence* newSequences = new Sequence[seqs.count + 1];
    for (size_t  i = 0; i < seqs.count; i++) {
      newSequences[i] = seqs.sequences[i];
    }
    newSequences[seqs.count] = seq;
    delete[] seqs.sequences;
    seqs.sequences = newSequences;
    seqs.totalElements += seq.size;
    seqs.count++;
    return true;
  }
  void freeSequence(Sequence& seq)
  {
    delete[] seq.data;
    seq.data = nullptr;
    seq.size = 0;
  }

  void freeSequences(Sequences& seqs)
  {
    for (size_t  i = 0; i < seqs.count; i++) {
      freeSequence(seqs.sequences[i]);
    }
    delete[] seqs.sequences;
    seqs.sequences = nullptr;
    seqs.count = 0;
    seqs.totalElements = 0;
  }

  bool readSequences(Sequences& seqs)
  {
    int seqSize = 0;
    while (std::cin >> seqSize) {
      if (seqSize < 0) {
        return false;
      }
      Sequence seq;
      seq.data = new int[seqSize];
      seq.size = seqSize;
      for (size_t  i = 0; i < static_cast<size_t>(seqSize); i++) {
        if (!(std::cin >> seq.data[i])) {
          delete[] seq.data;
          return false;
        }
      }
      if (!addSequence(seqs, seq)) {
        delete[] seq.data;
        return false;
      }
    }
    if (std::cin.fail() && !std::cin.eof()) {
      return false;
    }
    return true;
  }

  size_t calculateSize(const Sequences& seqs)
  {
    return seqs.totalElements;
  }

  size_t calculateMaxLength(const Sequences& seqs)
  {
    if (seqs.count == 0) return 0;
    size_t maxLen = seqs.sequences[0].size;
    for (size_t i = 1; i < seqs.count; i++) {
      if (seqs.sequences[i].size > maxLen) {
        maxLen = seqs.sequences[i].size;
      }
    }
    return maxLen;
  }

  size_t calculateMinLength(const Sequences& seqs)
  {
    if (seqs.count == 0) return 0;
    size_t minLen = seqs.sequences[0].size;
    for (size_t i = 1; i < seqs.count; i++) {
      if (seqs.sequences[i].size < minLen) {
        minLen = seqs.sequences[i].size;
      }
    }
    return minLen;
  }

  int countNegative(const Sequences& seqs)
  {
    int count = 0;
    for (size_t i = 0; i < seqs.count; i++) {
      for (size_t j = 0; j < seqs.sequences[i].size; j++) {
        if (seqs.sequences[i].data[j] < 0) {
          count++;
        }
      }
    }
    return count;
  }

  int countPositive(const Sequences& seqs)
  {
    int count = 0;
    for (size_t i = 0; i < seqs.count; i++) {
      for (size_t j = 0; j < seqs.sequences[i].size; j++) {
        if (seqs.sequences[i].data[j] > 0) {
          count++;
        }
      }
    }
    return count;
  }
  size_t countEmptySequences(const Sequences& seqs)
  {
    size_t count = 0;
    for (size_t i = 0; i < seqs.count; i++) {
      if (seqs.sequences[i].size == 0) {
        count++;
      }
    }
    return count;
  }
  double calculateAverage(const Sequences& seqs)
  {
    if (seqs.totalElements == 0) return 0.0;
    long long sum = 0;
    for (size_t i = 0; i < seqs.count; i++) {
      for (size_t j = 0; j < seqs.sequences[i].size; j++) {
        sum += seqs.sequences[i].data[j];
      }
    }
    return static_cast<double>(sum) / seqs.totalElements;
  }
  void printAllCharacteristics(const Sequences& seqs)
  {
    std::cout << calculateSize(seqs) << std::endl;
    std::cout << calculateMaxLength(seqs) << std::endl;
    std::cout << calculateMinLength(seqs) << std::endl;
    std::cout << countNegative(seqs) << std::endl;
    std::cout << countPositive(seqs) << std::endl;
    std::cout << countEmptySequences(seqs) << std::endl;
    std::cout << calculateAverage(seqs) << std::endl;
  }
  bool processTrait(const Sequences& seqs, const std::string& trait)
  {
    if (trait == "size") {
      std::cout << calculateSize(seqs) << std::endl;
      return true;
    }
    else if (trait == "maxln") {
      std::cout << calculateMaxLength(seqs) << std::endl;
      return true;
    }
    else if (trait == "minln") {
      std::cout << calculateMinLength(seqs) << std::endl;
      return true;
    }
    else if (trait == "negative") {
      std::cout << countNegative(seqs) << std::endl;
      return true;
    }
    else if (trait == "positive") {
      std::cout << countPositive(seqs) << std::endl;
      return true;
    }
    else if (trait == "empty") {
      std::cout << countEmptySequences(seqs) << std::endl;
      return true;
    }
    else if (trait == "average") {
      std::cout << calculateAverage(seqs) << std::endl;
      return true;
    }
    else if (trait == "all") {
      printAllCharacteristics(seqs);
      return true;
    }
    return false;
  }
}



int main(int argc, char* argv[])
{
  using namespace nabieva;

  if (argc != 2) {
    std::cerr << "incorrect count arg\n";
    return 4;
  }

  if (std::cin.eof()) {
    std::cerr << "empty input\n";
    return 6;
  }

  const std::string trait = argv[1];
  Sequences seqs = createSequences();

  if (!readSequences(seqs)) {
    freeSequences(seqs);
    if (std::cin.eof() && !std::cin.fail()) {
      std::cerr << "not enought elements\n";
      return 7;
    }
    if (!std::cin.fail()) {
      std::cerr << "memory allocation failed\n";
      return 1;
    }
    std::cerr << "wrong with element sequence\n";
    return 2;
  }

  if (seqs.count == 0 || seqs.totalElements == 0) {
    freeSequences(seqs);
    std::cerr << "no elements\n";
    return 3;
  }

  if (!processTrait(seqs, trait)) {
    std::cout << "<NOT SUPPORT>\n";
    freeSequences(seqs);
    return 5;
  }
  freeSequences(seqs);
  return 0;
}
