#include <iostream>

int main(int argc, char* argv[]) {
  int** massive_rezults = new int*[10000];
  size_t poz = 0;
  size_t a;
  while (std::cin >> a && !std::cin.eof()) {
    int* massive_sub = new int[a + 1];
    massive_sub[0] = a;
    for (size_t i = 1; i < a + 1; ++i) {
      std::cin >> massive_sub[i];
    }
    massive_rezults[poz] = massive_sub;
    poz++;
  }
  if (argv[1][0] == 's' && argv[1][1] == 'i' && argv[1][2] == 'z' && argv[1][3] == 'e') {
    for (size_t i = 0; i < poz; ++i) {
      std::cout << massive_rezults[i][0] << "\n";
    }
  } else if (argv[1][0] == 'm' && argv[1][1] == 'a' && argv[1][2] == 'x' && argv[1][3] == 'l' && argv[1][4] == 'n') {
    size_t ma = 0;
    for (size_t i = 0; i < poz; ++i) {
      if (massive_rezults[i][0] > ma) {
        ma = massive_rezults[i][0];
      }
    }
    std::cout << ma;
  } else if (argv[1][0] == 'm' && argv[1][1] == 'i' && argv[1][2] == 'n' && argv[1][3] == 'l' && argv[1][4] == 'n') {
    if (poz > 0) {
      size_t mi = massive_rezults[0][0];
      for (size_t i = 0; i < poz; ++i) {
        if (massive_rezults[i][0] < mi) {
          mi = massive_rezults[i][0];
        }
      }
      std::cout << mi;
    } else {
      std::cout << 0;
    }
  }
}
