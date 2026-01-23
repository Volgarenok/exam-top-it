#include <fstream>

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
      std::cout << size << " ";
      op << size << "\n";
    }
  }
}