#include <cstring>
#include <iostream>
#include <cstddef>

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
  size_t emptySeq = 0;
  size_t maxLen = 0;
  constexpr size_t cmdsSize = 3;
  const char *cmds[cmdsSize]{"size", "maxln", "empty"};
  if (argc != 2) {
    std::cerr << "not enought args";
    return 4;
  }
  if (find(cmds, cmds + cmdsSize, argv[1]) == cmds + cmdsSize) {
    std::cerr << "<NOT SUPPORT>\n";
    return 5;
  }
  int **sequense_vec = nullptr;
  size_t size = 0;
  size_t totalSize = 0;
  size_t len = 0;
  while (std::cin >> len) {
    if (len == 0) {
      ++emptySeq;
      continue;
    }
    try {
      int **tmp = new int *[size + 1]();
      for (size_t i = 0; i < size; ++i) {
        tmp[i] = sequense_vec[i];
      }
      ++size;
      delete[] sequense_vec;
      sequense_vec = tmp;
    } catch (...) {
      std::cerr << "bad alloc\n";
      return 1;
      clear(sequense_vec, size);
    }
    try {
      int *tmp = new int[len]();
      sequense_vec[size - 1] = tmp;
    } catch (...) {
      std::cerr << "bad alloc\n";
      return 1;
      clear(sequense_vec, size);
    }
    for (size_t i = 0; i < len; ++i) {
      std::cin >> sequense_vec[size - 1][i];
      if (std::cin.eof()) {
        std::cerr << "not enought arguments\n";
        return 7;
        clear(sequense_vec, size);
      }
      if (std::cin.fail()) {
        std::cerr << "not a number\n";
        return 2;
        clear(sequense_vec, size);
      }
    }
    totalSize += len;
    maxLen = std::max(maxLen, len);
  }
  if (emptySeq == 0) {
    std::cerr << "empty input";
    return 6;
    clear(sequense_vec, size);
  }
  if (sequense_vec == nullptr) {
    std::cerr << "only zero sequences\n";
    return 3;
    clear(sequense_vec, size);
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
