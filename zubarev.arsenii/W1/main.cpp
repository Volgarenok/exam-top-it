#include <iostream>
#include <cstring>


struct Sequence {
  int* data;
  size_t size;
};

void freeSequences(Sequence* seqs, size_t count) {
  for (size_t i = 0; i < count; ++i) {
    delete[] seqs[i].data;
  }
  delete[] seqs;
}

int main(int argc, char* argv[]) {

  if (argc != 2) {
    std::cerr << "Invalid arguments\n";
    return 4;
  }

  const char* trait = argv[1];

  bool supported =
    strcmp(trait, "size") == 0 ||
    strcmp(trait, "positive") == 0 ||
    strcmp(trait, "negative") == 0 ||
    strcmp(trait, "empty") == 0;

  if (!supported) {
    std::cout << "<NOT SUPPORT>\n";
    return 5;
  }

  

}
