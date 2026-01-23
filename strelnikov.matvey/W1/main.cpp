#include <cstddef>
#include <iostream>
#include <new>
#include <cstring>
#include <stdexcept>

bool check_trait(const char *trait)
{
  if (trait == nullptr)
    return false;
  return (std::strcmp(trait, "negative") == 0) || (std::strcmp(trait, "minln") == 0)
         || (std::strcmp(trait, "size") == 0);
}

size_t size(int **seq, size_t *leng, size_t cnt)
{
  size_t res = 0;
  for (size_t i = 0; i < cnt; ++i) {
    for (size_t j = 0; j < leng[i]; ++j) {
      if (seq[i][j] < 0) {
        ++res;
      }
    }
  }
  return res;
}

size_t negative(int **seq, size_t *leng, size_t cnt)
{
  size_t res = 0;
  for (size_t i = 0; i < cnt; ++i) {
    for (size_t j = 0; j < leng[i]; ++j) {
      ++res;
    }
  }
  return res;
}

size_t minln(int **seq, size_t *leng, size_t cnt)
{
  if (cnt == 0) {
    std::cout << 0 << "\n";
    return 0;
  }
  size_t res = leng[0];
  for (size_t i = 1; i < cnt; ++i) {
    if (leng[i] < res) {
      res = leng[i];
    }
  }
  return res;
}

bool resize_seq(int ***seq, size_t **leng, size_t cnt, size_t &capacity)
{
  size_t new_capacity = (capacity == 0) ? 1 : capacity * 2;

  int **new_seq = nullptr;
  size_t *new_leng = nullptr;

  try {
    new_seq = new int *[new_capacity];
    new_leng = new size_t[new_capacity];
  } catch (const std::bad_alloc &e) {
    return false;
  }

  for (size_t i = 0; i < cnt; ++i) {
    new_seq[i] = (*seq)[i];
    new_leng[i] = (*leng)[i];
  }

  delete[] *seq;
  delete[] *leng;

  *seq = new_seq;
  *leng = new_leng;
  capacity = new_capacity;

  return true;
}

int **input_arrays(size_t &count, size_t **leng_out)
{
  size_t capacity = 0;
  size_t cnt = 0;

  int **seq = nullptr;
  size_t *leng = nullptr;

  *leng_out = nullptr;

  size_t n;
  while (true) {
    if (!(std::cin >> n)) {
      if (std::cin.eof()) {
        if (cnt == 0) {
          throw std::logic_error("no input");
        } else {
          break;
        }
      } else {
        throw std::logic_error("invalid num");
      }
    }

    if (cnt == capacity) {
      if (!resize_seq(&seq, &leng, cnt, capacity)) {
        for (size_t i = 0; i < cnt; ++i) {
          delete[] seq[i];
        }
        delete[] seq;
        delete[] leng;
        throw std::bad_alloc{};
      }
      *leng_out = leng;
    }

    int *arr = nullptr;
    if (n > 0) {
      try {
        arr = new int[n];
      } catch (...) {
        for (size_t i = 0; i < cnt; ++i) {
          delete[] seq[i];
        }
        delete[] seq;
        delete[] leng;
        throw std::bad_alloc{};
      }

      for (size_t i = 0; i < n; ++i) {
        if (!(std::cin >> arr[i])) {
          delete[] arr;
          for (size_t i = 0; i < cnt; ++i) {
            delete[] seq[i];
          }
          delete[] seq;
          delete[] leng;
          if (std::cin.eof()) {
            throw std::logic_error("not enough elem");
          } else {
            throw std::logic_error("invalid num");
          }
        }
      }
    }

    seq[cnt] = arr;
    leng[cnt] = n;
    ++cnt;
  }

  count = cnt;
  *leng_out = leng;
  return seq;
}

int main(int argc, char **argv)
{
  if (argc != 2) {
    return 4;
  }
  if (!check_trait(argv[1])) {
    std::cout << "Not support\n";
    return 5;
  }

  size_t cnt = 0;
  size_t *leng = nullptr;
  int **seq = nullptr;

  try {
    seq = input_arrays(cnt, &leng);
  } catch (const std::bad_alloc &e) {
    return 1;
  } catch (const std::logic_error &e) {
    const char *mes = e.what();
    if (std::strcmp(mes, "invalid num") == 0) {
      return 2;
    } else if (std::strcmp(mes, "no input") == 0) {
      return 6;
    } else if (std::strcmp(mes, "not enough elem") == 0) {
      return 7;
    } else if (std::strcmp(mes, "negative leng") == 0) {
      return 4;
    } else {
      return 2;
    }
  }

  if (seq == nullptr) {
    return 1;
  }

  if (std::strcmp(argv[1], "negative") == 0) {
    std::cout << negative(seq, leng, cnt) << '\n';
  } else if (std::strcmp(argv[1], "minln") == 0) {
    std::cout << minln(seq, leng, cnt) << '\n';
  } else if (std::strcmp(argv[1], "size") == 0) {
    std::cout << size(seq, leng, cnt) << '\n';
  }

  for (size_t i = 0; i < cnt; ++i) {
    delete[] seq[i];
  }
  delete[] seq;
  delete[] leng;

  return 0;
}
