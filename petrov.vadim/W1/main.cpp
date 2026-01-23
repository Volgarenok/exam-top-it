#include <iostream>
#include <cstddef>

namespace petrov
{
  int** extendSeq(int** old, size_t k);
  size_t* extendLen(size_t* old, size_t k);
  bool checkElements(size_t* lens, size_t k);
  size_t size(size_t* lens, size_t k);
  void maxseq(int** seq, size_t* lens, size_t k);
  void minseq(int** seq, size_t* lens, size_t k);
  bool compare(const char* a, const char* b);
}

bool petrov::compare(const char* a, const char* b)
{
  while (*a != '\0' && *b != '\0')
  {
    if (*a != *b)
    {
      return false;
    }
    ++a;
    ++b;
  }

  return (*a == '\0' && *b == '\0');
}

size_t petrov::size(size_t* lens, size_t k)
{
  size_t res = 0;
  for(size_t i = 0; i < k; ++i)
  {
    res += lens[i];
  }
  return res;
}

void petrov::maxseq(int** seq, size_t* lens, size_t k)
{
  size_t m = 0;
  for (size_t i = 1; i < k; ++i)
  {
    if (lens[i] > lens[m])
    {
      m = i;
    }
  }
  std::cout << lens[m];

  for (size_t j = 0; j < lens[m]; ++j)
  {
    std::cout << " " << seq[m][j];
  }
  std::cout << "\n";
}

void petrov::minseq(int** seq, size_t* lens, size_t k)
{
  size_t m = 0;
  while (m < k && lens[m] == 0)
  {
    m++;
  }

  for (size_t i = m + 1; i < k; ++i)
  {
    if (lens[i] > 0 && lens[i] < lens[m])
    {
      m = i;
    }
  }
  std::cout << lens[m];

  for (size_t j = 0; j < lens[m]; ++j)
  {
    std::cout << " " << seq[m][j];
  }
  std::cout << "\n";
}

bool petrov::checkElements(size_t* lens, size_t k)
{
  for(size_t i = 0; i < k; ++i)
  {
    if(lens[i] > 0)
    {
      return true;
    }
  }
  return false;
}

size_t* petrov::extendLen(size_t* old, size_t k)
{
  size_t* arr = nullptr;
  try
  {
    arr = new size_t[k + 5];
  }
  catch(...)
  {
    return nullptr;
  }

  for(size_t i =0; i < k; ++i)
  {
    arr[i] = old[i];
  }
  delete[] old;
  return arr;
}

int** petrov::extendSeq(int** old, size_t k)
{
  int** arr = nullptr;
  try
  {
    arr = new int*[k + 1];
  }
  catch(...)
  {
    return nullptr;
  }

  for(size_t i = 0; i < k; ++i)
  {
    arr[i] = old[i];
  }
  delete[] old;
  return arr;
}

int main(int argc, char** argv)
{
  if(argc != 2)
  {
    std::cerr << "Only one argument\n";
    return 4;
  }
  char* trait = argv[1];

  const char* h[] =
  {
    "size",
    "median",
    "maxln",
    "maxseq",
    "minln",
    "minseq",
    "negative",
    "positive",
    "medianln",
    "empty",
    "sum-negative",
    "sum-positive",
    "average",
    "sigma",
    "dobsov",
    "all"
  };

  bool f = false;
  for (size_t i = 0; i < 16; ++i)
  {
    if (petrov::compare(trait, h[i]))
    {
      f = true;
      break;
    }
  }

  if (!f)
  {
    std::cerr << "bad input\n";
    return 5;
  }


  int** seqs = nullptr;
  size_t* lens = nullptr;
  size_t scount = 0;

  int n;
  bool flag = false;
  while (std::cin >> n)
  {
    flag = true;
    if (n < 0)
    {
      std::cerr << "bad size\n";
      return 2;
    }

    lens = petrov::extendLen(lens, scount);
    if (!lens)
    {
      for (size_t i = 0; i < scount; ++i)
      {
        delete[] seqs[i];
      }
      delete[] lens;
      delete[] seqs;
      std::cerr << "memory failed\n";
      return 1;
    }

    seqs = petrov::extendSeq(seqs, scount);
    if (!seqs)
    {
      for (size_t i = 0; i < scount; ++i)
      {
        delete[] seqs[i];
      }
      delete[] lens;
      delete[] seqs;
      std::cerr << "memory failed\n";
      return 1;
    }

    lens[scount] = n;

    int* arr = nullptr;
    if (n > 0)
    {
      try
      {
        arr = new int[n];
      }
      catch(...)
      {
        delete[] lens;
        delete[] seqs;
        std::cerr << "bad memory\n";
        return 1;
      }

      for (int i = 0; i < n; ++i)
      {
        if (!(std::cin >> arr[i]))
        {
          delete[] lens;
          delete[] seqs;
          delete[] arr;
          std::cerr << "not enough elements\n";
          return 7;
        }
      }
    }
    seqs[scount] = arr;
    scount++;
  }

  if (!flag)
  {
    delete[] lens;
    delete[] seqs;
    std::cerr << "Input is empty\n";
    return 6;
  }

  if (!petrov::checkElements(lens, scount))
  {
    delete[] lens;
    delete[] seqs;
    std::cerr << "No elements in input\n";
    return 3;
  }

  if(petrov::compare(trait, "size"))
  {
    size_t sizeAnswer = petrov::size(lens, scount);
    std::cout << sizeAnswer << "\n";
  }
  else if(petrov::compare(trait, "maxseq"))
  {
    petrov::maxseq(seqs, lens, scount);
  }
  else if(petrov::compare(trait, "minseq"))
  {
    petrov::minseq(seqs, lens, scount);
  }
  else
  {
    std::cerr << "<NOT SUPPORT>\n";
  }

  for (size_t i = 0; i < scount; ++i)
  {
    delete[] seqs[i];
  }
  delete[] seqs;
  delete[] lens;

  return 0;
}
