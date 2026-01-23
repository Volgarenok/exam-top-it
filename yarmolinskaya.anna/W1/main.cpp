#include <iostream>
#include <new>
#include <cstring>

using namespace yarmolinskaya {
int fail(int code, const char* msg) {
    std::cerr << msg << "\n";
    return code;
}

void free_all(int** sequences, int* lengths, int seq_count) {
    if (sequences) {
        for (int i = 0; i < seq_count; ++i) {
            delete[] sequences[i];
        }
    }
    delete[] sequences;
    delete[] lengths;
}

int main(int argc, char* argv[]) {
  if (argc != 2) {
    return fail(4, "Invalid command line arguments");
}

  const char* trait = argv[1];

  bool is_size     = std::strcmp(trait, "size") == 0;
  bool is_positive = std::strcmp(trait, "positive") == 0;
  bool is_negative = std::strcmp(trait, "negative") == 0;
  bool is_empty    = std::strcmp(trait, "empty") == 0;
  bool is_all      = std::strcmp(trait, "all") == 0;

  if (!(is_size || is_positive || is_negative || is_empty || is_all)) {
   std::cout << "<NOT SUPPORT>\n";
   return util::fail(0, "Empty input");
}


