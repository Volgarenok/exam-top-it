#include <iostream>
#include <cstring>
#include <algorithm>
#include <cmath>
#include <new>

const int ERR_MEMORY = 1;
const int ERR_BAD_NUM = 2;
const int ERR_ONLY_EMPTY = 3;
const int ERR_ARGS = 4;
const int ERR_BAD_TRAIT = 5;
const int ERR_EMPTY_INPUT = 6;
const int ERR_INCOMPLETE = 7;

struct SequencesData {
  int** data;
  int* sizes;
  int count;
};

int main(int argc, char* argv[]) {
  if (argc != 2) {
    std::cerr << "Error: Invalid command line arguments" << std::endl;
    return ERR_ARGS;
  }

  const char* trait = argv[1];

  SequencesData data = readAllSequences();
}