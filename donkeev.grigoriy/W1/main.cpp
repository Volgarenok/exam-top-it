#include <iostream>
#include <cstring>

namespace donkeev
{
  bool isCorrectTrait(const char*);
  std::istream& reading(std::istream& input, int& target);
  int* readingSinglSeq();
  int** resize(int**, size_t&);
  int** readingFullSeq(int**, size_t&);
}

bool donkeev::isCorrectTrait(const char* trait)
{
  bool trueTrait = false;
  trueTrait = trueTrait || strcmp(trait, "size") == 0;
  trueTrait = trueTrait || strcmp(trait, "median") == 0;
  trueTrait = trueTrait || strcmp(trait, "maxln") == 0;
  trueTrait = trueTrait || strcmp(trait, "maxseq") == 0;
  trueTrait = trueTrait || strcmp(trait, "minln") == 0;
  trueTrait = trueTrait || strcmp(trait, "minseq") == 0;
  trueTrait = trueTrait || strcmp(trait, "negative") == 0;
  trueTrait = trueTrait || strcmp(trait, "positive") == 0;
  trueTrait = trueTrait || strcmp(trait, "medianln") == 0;
  trueTrait = trueTrait || strcmp(trait, "empty") == 0;
  trueTrait = trueTrait || strcmp(trait, "sum-negative") == 0;
  trueTrait = trueTrait || strcmp(trait, "sum-positive") == 0;
  trueTrait = trueTrait || strcmp(trait, "average") == 0;
  trueTrait = trueTrait || strcmp(trait, "sigma") == 0;
  trueTrait = trueTrait || strcmp(trait, "dobsov") == 0;
  trueTrait = trueTrait || strcmp(trait, "all") == 0;
  return trueTrait;
}

std::istream& donkeev::reading(std::istream& input, int& target)
{
  return input >> target;
}

int* donkeev::readingSinglSeq()
{
  int size = 0;
  size_t errorCode = 0;
  std::cin >> size;
  if (!(std::cin >> size))
  {
    if (std::cin.eof()) 
    {
      return nullptr;
    }
    else 
    {
      errorCode = 2;
      return nullptr;
    }
  }
  else if (size == 0)
  {
    errorCode = 3;
    return nullptr;
  }
  else if (size < 0)
  {
    errorCode = 2;
    return nullptr;
  }
  int* seq = nullptr;
  try {
    seq = new int[size];
  } 
  catch (const std::bad_alloc&) {
    throw std::bad_alloc();
  }
  for (size_t i = 0; i < size; ++i)
  {
    std::cin >> seq[i];
    if (!std::cin)
    {
      delete [] seq;
      errorCode = 2;
    }
  }
  return seq;
}
int** donkeev::resize(int** data, size_t& size)
{
  int** temp = nullptr;
  try {
    temp = new int*[size + 1];
  } 
  catch (const std::bad_alloc&) {
    throw std::bad_alloc();
  }
  for (size_t i = 0; i < size; ++i)
  {
    temp[i] = data[i];
  }
  for (size_t i = 0; i < size; ++i)
  {
    delete [] data[i];
  }
  delete [] data;
  ++size;
  data = temp;
  return data;
}
int** donkeev::readingFullSeq(int** seq, size_t& size)
{
  size_t i = 0;
  seq[i] = readingSinglSeq();
  while (seq[i] != nullptr)
  {
    try
    {
      donkeev::resize(seq, size);
    }
    catch(...)
    {
      throw;
    }
    ++i;
    seq[i] = readingSinglSeq();
  }
  delete [] seq[i];
}

int main(int argc, char** argv)
{
  if (argc > 2)
  {
    std::cerr << "Too many arguments\n";
    return 4;
  }
  else if (argc < 2)
  {
    std::cerr << "Lack of arguments\n";
    return 4;
  }
  if (!donkeev::isCorrectTrait(argv[1]))
  {
    std::cerr << "There is no such trait\n";
    return 5;
  }
  int** data = nullptr;
  size_t size = 0;
  try {
    data = new int*[1];
  } 
  catch (const std::bad_alloc&) {
    std::cerr << "Memory error\n";
    return 1;
  }
  ++size;
  donkeev::readingFullSeq(data, size);
}
