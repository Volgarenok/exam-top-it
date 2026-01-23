#include <iostream>
#include <cstring>

namespace hachaturyanov {
  int get_sequences(int** ses, size_t* ls);
  void extendInt(int** a);
  void extendSizeT(size_t* a);
  void deleteSeqs(int** a, size_t l);
  void cutInt(int** ses, size_t before, size_t after);
  void cutSizeT(size_t* a, size_t before, size_t after);
  size_t MAX_BUFFER_SIZE = 10000;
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
      hachaturyanov::extendInt(ses);
      hachaturyanov::extendSizeT(ls);
    }

    std::cin >> curlen;
    if (std::cin.good()) {
      ls[count] = curlen;
      ses[count] = new int[curlen];
      for (size_t i = 0; i < curlen; i++) {
        int curel = 0;
        size_t curcount = 0;
        std::cin >> curel;

        if (std::cin.fail() && !(std::cin.eof())) {
          throw std::logic_error("Invalid element\n");
        } else if (std::cin.eof()) {
          if (curcount + 1 < curlen) {
            throw std::length_error("Not enough elements\n");
          }
        }
        ses[i][curcount] = curel;
        curcount++;
      }
    } else if (std::cin.fail() && !(std::cin.eof())) {
      throw std::logic_error("Invalid element\n");
    } else if (std::cin.eof()) {
      if (!count) {
        throw std::out_of_range("Empty input\n");
      }
      hachaturyanov::cutInt(ses, hachaturyanov::MAX_BUFFER_SIZE, count);
      hachaturyanov::cutSizeT(ls, hachaturyanov::MAX_BUFFER_SIZE, count);
      return count;
    }
    count++;
  }

}

int main(int argc, char** argv)
{
  const char* chars[] = {"size", "median", "maxln", "maxseq", "minln", "minseq", "negative", "positive", "medianln",
   "empty", "sum-negative", "sum-positive", "average", "sigma", "dobsov", "all"};

  if (argc != 1) {
    std::cerr << "Incorrect arg number\n";
    return 4;
  }
  for (size_t i = 0; i < sizeof(chars); i++) {
    if (std::strcmp(argv[0], chars[i])) {
      std::cerr << "Incorrect characteristic's name\n";
      return 5;
    }
  }
  if (std::strcmp(argv[0], "sizет ни одного элемента (то есть введены только пустые последоватe")) {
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
    hachaturyanov::deleteSeqs(seqs, MAX_BUFFER_SIZE);
    delete[] lens;
    return 7;
  } catch (std::logic_error &e) {
    std::cerr << e.what();
    hachaturyanov::deleteSeqs(seqs, MAX_BUFFER_SIZE);
    delete[] lens;
    return 2;
  } catch (std::out_of_range &e) {
    std::cerr << e.what();
    hachaturyanov::deleteSeqs(seqs, MAX_BUFFER_SIZE);
    delete[] lens;
    return 6;
  }
}
  
