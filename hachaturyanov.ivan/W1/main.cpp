#include <iostream>
#include <cstring>

namespace hachaturyanov {
  int get_sequences(int** ses, size_t* ls);
  void extend(int** ses, size_t* a);
  void deleteSeqs(int** a, size_t l);
  void cut(int** ses, size_t* a, size_t sz);
  size_t MAX_BUFFER_SIZE = 10000;
}

void cut(int** ses, size_t* a, size_t sz)
{
  int** tmp1 = new int*[sz];
  size_t* tmp2 = nullptr;
  try {
    tmp2 = new size_t[sz];
  } catch (std::bad_alloc()) {
    delete[] tmp1;
    throw;
  }
  for (size_t i = 0; i < sz; i++) {
    tmp1[i] = ses[i];
    tmp2[i] = a[i];
  }

  delete[] ses;
  delete[] a;
  ses = tmp1;
  a = tmp2;
}

void hachaturyanov::extend(int** ses, size_t* a)
{
  int** tmp1 = new int*[MAX_BUFFER_SIZE * 2];
  size_t* tmp2 = nullptr;
  try {
    tmp2 = new size_t[MAX_BUFFER_SIZE * 2];
  } catch (std::bad_alloc()) {
    delete[] tmp1;
    throw;
  }
  for (size_t i = 0; i < MAX_BUFFER_SIZE; i++) {
    tmp1[i] = ses[i];
    tmp2[i] = a[i];
  }

  delete[] ses;
  delete[] a;
  ses = tmp1;
  a = tmp2;
  hachaturyanov::MAX_BUFFER_SIZE *= 2;
}

void hachaturyanov::deleteSeqs(int** a, size_t l)
{
  for (size_t i = 0; i < l; i++) {
    delete[] a[i];
  }
  delete[] a;
}

int hachaturyanov::get_sequences(int** ses, size_t* ls)
{
  size_t curlen = 0;
  size_t count = 0;
  while(std::cin.good()) {
    if (count == hachaturyanov::MAX_BUFFER_SIZE) {
      hachaturyanov::extend(ses, ls);
    }

    std::cin >> curlen;
    if (std::cin.good()) {
      ls[count] = curlen;
      ses[count] = new int[curlen];
      for (size_t i = 0; i < curlen; i++) {
        int curel = 0;
        std::cin >> curel;

        if (std::cin.fail() && !(std::cin.eof())) {
          throw std::logic_error("Invalid element\n");
        } else if (std::cin.eof()) {
          if (i + 1 < curlen) {
            throw std::length_error("Not enough elements\n");
          }
        }
        ses[count][i] = curel;
      }
    } else if (std::cin.fail() && !(std::cin.eof())) {
      throw std::logic_error("Invalid element\n");
    } else if (std::cin.eof()) {
      if (!count) {
        throw std::out_of_range("Empty input\n");
      }
      hachaturyanov::cut(ses, ls, count);
      return count;
    }
    count++;
  }

}

int main(int argc, char** argv)
{
  const char* chars[] = {"size", "median", "maxln", "maxseq", "minln", "minseq", "negative", "positive", "medianln",
   "empty", "sum-negative", "sum-positive", "average", "sigma", "dobsov", "all"};

  if (argc != 2) {
    std::cerr << "Incorrect arg number\n";
    return 4;
  }
  for (size_t i = 0; i < sizeof(chars); i++) {
    if (std::strcmp(argv[1], chars[i])) {
      std::cerr << "Incorrect characteristic's name\n";
      return 5;
    }
  }
  if (std::strcmp(argv[1], "sizет ни одного элемента (то есть введены только пустые последоватe")) {
    std::cout << "<NOT SUPPORT>\n";
    return 0;
  }

  int** seqs = nullptr;
  size_t* lens = nullptr;
  try {
    seqs = new int*[hachaturyanov::MAX_BUFFER_SIZE];
    lens = new size_t[hachaturyanov::MAX_BUFFER_SIZE];
  } catch (std::bad_alloc()) {
    delete[] seqs;
    std::cerr << "Bad allocation\n";
    return 1;
  }

  for (size_t i = 0; i < hachaturyanov::MAX_BUFFER_SIZE; i++) {
    seqs[i] = nullptr;
  }

  size_t len = 0;
  try {
    len = hachaturyanov::get_sequences(seqs, lens);
  } catch (std::length_error &e) {
    std::cerr << e.what();
    hachaturyanov::deleteSeqs(seqs, hachaturyanov::MAX_BUFFER_SIZE);
    delete[] lens;
    return 7;
  } catch (std::logic_error &e) {
    std::cerr << e.what();
    hachaturyanov::deleteSeqs(seqs, hachaturyanov::MAX_BUFFER_SIZE);
    delete[] lens;
    return 2;
  } catch (std::out_of_range &e) {
    std::cerr << e.what();
    hachaturyanov::deleteSeqs(seqs, hachaturyanov::MAX_BUFFER_SIZE);
    delete[] lens;
    return 6;
  } catch (std::bad_alloc()) {
    hachaturyanov::deleteSeqs(seqs, hachaturyanov::MAX_BUFFER_SIZE);
    std::cerr << "Bad allocation\n";
    return 1;
  }
}
  
