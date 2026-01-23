#include <iostream>

int main(int argc, char** argv) {
  int** massive_rezults = new int*[10000];
  size_t poz = 0;
  size_t a;
  if (argc == 0) {
    std::cerr << "no enter\n";
    return 6;
  }
  if (argc != 2) {
    std::cerr << "not correct arguments\n";
    return 4;
  }
  while (std::cin >> a && !std::cin.eof()) {
    if (std::cin.fail()) {
      std::cerr << "err, its not a number/digit/chislo\n";
      return 2;
    }
    if (!a) {
      std::cerr << "too small number\n";
      return 3;
    }
    int* massive_sub = new int[a + 1];
    massive_sub[0] = a;
    for (size_t i = 1; i < a + 1; ++i) {
      std::cin >> massive_sub[i];
      if (std::cin.eof()) {
        std::cerr << "not enough\n";
        return 7;
      }
    }
    if (std::cin.fail()) {
      std::cerr << "err, its not a number/digit/chislo\n";
      return 2;
    }
    massive_rezults[poz] = massive_sub;
    poz++;
    if (poz == 10000) {
      std::cerr << "err, not enough memory\n";
      return 1;
    }
  }
  if (argv[1][0] == 's' && argv[1][1] == 'i' && argv[1][2] == 'z' && argv[1][3] == 'e') {
    for (size_t i = 0; i < poz; ++i) {
      std::cout << massive_rezults[i][0] << "\n";
    }
    return 0;
  } else if (argv[1][0] == 'm' && argv[1][1] == 'a' && argv[1][2] == 'x' && argv[1][3] == 'l' && argv[1][4] == 'n') {
    int ma = massive_rezults[0][0];
    for (size_t i = 0; i < poz; ++i) {
      if (massive_rezults[i][0] > ma) {
        ma = massive_rezults[i][0];
      }
    }
    std::cout << ma;
    return 0;
  } else if (argv[1][0] == 'm' && argv[1][1] == 'i' && argv[1][2] == 'n' && argv[1][3] == 'l' && argv[1][4] == 'n') {
    if (poz > 0) {
      int mi = massive_rezults[0][0];
      for (size_t i = 0; i < poz; ++i) {
        if (massive_rezults[i][0] < mi) {
          mi = massive_rezults[i][0];
        }
      }
      std::cout << mi;
    } else {
      std::cout << 0;
    }
    return 0;
  } else {
    std::cerr << "uniknown characteristics\n";
    return 5;
  }
}
