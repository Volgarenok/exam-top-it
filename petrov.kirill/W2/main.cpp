#include <fstream>
#include <iostream>

int main(int argc, char** argv) {
  if (argv[1][0] == 's' && argv[1][1] == 'i' && argv[1][2] == 'z' && argv[1][3] == 'e') {
    std::ofstream op(argv[2]);
    for (size_t i = 3; i < argc; ++i) {
      size_t size = 0;
      std::ifstream in(argv[i]);
      int c;
      while (!in.eof()) {
        in >> c;
        size++;
      }
      std::cout << size << "\n";
      op << size << "\n";
    }
  } else if (argv[1][0] == 'm' && argv[1][1] == 'a' && argv[1][2] == 'x' && argv[1][3] == 'l' && argv[1][4] == 'n') {
    std::ofstream op(argv[2]);
    size_t ma = 0;
    for (size_t i = 3; i < argc; ++i) {
      std::ifstream in(argv[i]);
      size_t s = 0;
      int q;
      while (!in.eof()) {
        in >> q;
        s++;
      }
      if (s > ma) {
        ma = s;
      }
    }
    std::cout << ma << "\n";
    op << ma;
  } else if (argv[1][0] == 'm' && argv[1][1] == 'i' && argv[1][2] == 'n' && argv[1][3] == 'l' && argv[1][4] == 'n') {
    std::ofstream op(argv[2]);
    size_t mi;
    for (size_t i = 3; i < argc; ++i) {
      std::ifstream in(argv[i]);
      size_t s = 0;
      int q;
      while (!in.eof()) {
        in >> q;
        s++;
      }
      if (i == 3) {
        mi = s;
      } else {
        if (s < mi) {
          mi = s;
        }
      }
    }
    std::cout << mi << "\n";
    op << mi;
  }
}
