#include <iostream>
#include <fstream>
#include <cstring>

const char *const *find(const char *const *start, const char *const *end, const char *target)
{
  for (const char *const *str = start; str < end; ++str) {
    if (std::strcmp(*str, target) == 0) {
      return str;
    }
  }
  return end;
}

void clear(int **sequense_vec, size_t size)
{
  for (size_t i = 0; i < size; ++i) {
    delete[] sequense_vec[i];
  }
  delete[] sequense_vec;
}
int main(int argc, char *argv[])
{
  size_t lens[10000]{};
  if (argc < 4) {
    std::cerr << "";
    return 4;
  }
  std::ofstream out(argv[1]);
  if (!out.is_open()) {
    return 11;
  }
  size_t emptySeq = 0;
  size_t maxLen = 0;
  constexpr size_t cmdsSize = 3;
  const char *cmds[cmdsSize]{"size", "maxln", "empty"};
  int **sequense_vec = nullptr;
  size_t size = 0;
  size_t totalSize = 0;
  size_t len = 0;
  for (size_t j = 0; j < static_cast< size_t >(argc - 2); ++j) {
    std::ifstream in(argv[j + 1]);
    if (!in.is_open()) {
      clear(sequense_vec, size);
      return 11;
    }
    while (std::cin >> len) {
      if (len == 0) {
        ++emptySeq;
        continue;
      }
      int **tmp_vec = nullptr;
      try {
        tmp_vec = new int *[size + 1]();
        for (size_t i = 0; i < size; ++i) {
          tmp_vec[i] = sequense_vec[i];
        }
        int *tmp = new int[len]();
        tmp_vec[size] = tmp;
        ++size;
        delete[] sequense_vec;
        sequense_vec = tmp_vec;
      } catch (...) {
        std::cerr << "bad alloc\n";
        clear(tmp_vec, size + 1);
        clear(sequense_vec, size);
        return 1;
      }
      for (size_t i = 0; i < len; ++i) {
        std::cin >> sequense_vec[size - 1][i];
        if (std::cin.eof()) {
          std::cerr << "not enought arguments\n";
          clear(sequense_vec, size);
          return 13;
        }
        if (std::cin.fail()) {
          std::cerr << "not a number\n";
          clear(sequense_vec, size);
          return 2;
        }
      }
      totalSize += len;
      lens[size - 1] = len;
      maxLen = std::max(maxLen, len);
    }
  }
  for (size_t i = 0; i < size; ++i) {
    for (size_t j = 0; j < lens[i]; ++j) {
      out << sequense_vec[i][j];
      if (j != lens[i] - 1) {
        out << ' ';
      }
    }
    out << '\n';
  }
  if (find(cmds, cmds + cmdsSize, argv[1]) == cmds + cmdsSize) {
    std::cerr << "<NOT SUPPORT>\n";
    return 5;
  }
  if (emptySeq == 0) {
    std::cerr << "empty input";
    return 6;
  }
  if (sequense_vec == nullptr) {
    std::cerr << "only zero sequences\n";
    return 3;
  }
  if (std::strcmp(argv[1], cmds[0]) == 0) {
    std::cout << totalSize << '\n';
  } else if (std::strcmp(argv[1], cmds[1]) == 0) {
    std::cout << maxLen << '\n';
  } else if (std::strcmp(argv[1], cmds[2]) == 0) {
    std::cout << emptySeq << '\n';
  }
  clear(sequense_vec, size);
}
