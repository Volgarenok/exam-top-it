#include <iostream>
#include <cmath>
#include

int main(int argc, char* argv[]) {
  if (argc != 2) {
   std::cerr<< "invalid arguments\n";
   return 4;
}
  bool is_size     = std::strcmp(trait, "size") == 0;
  bool is_positive = std::strcmp(trait, "positive") == 0;
  bool is_negative = std::strcmp(trait, "negative") == 0;
  bool is_empty    = std::strcmp(trait, "empty") == 0;
  bool is_all      = std::strcmp(trait, "all") == 0;

  if (!(is_size || is_positive || is_negative || is_empty || is_all)) {
    std::cout << "<NOT SUPPORT>\n";
    return 0;
    }
