#include <iostream>
#include <string>

namespace bukreev
{
  constexpr size_t initialSize = 4;

  int getTrait(std::string traitName);
  int readAll(std::istream& in, int*** sequences, size_t** lenghts, size_t& count);
  void growAll(int*** seqs, size_t** lens, size_t& capacity);
  int readSequence(std::istream& in, int** seq, size_t& len);
  size_t size(size_t* lens, size_t count);
  size_t maxln(size_t* lens, size_t count);
  size_t minln(size_t* lens, size_t count);
}

int main(int argc, char* argv[])
{
  if (argc < 2 || argc > 2)
  {
    return 4;
  }

  std::string traitName = argv[1];

  int trait = bukreev::getTrait(traitName);
  if (trait == 0)
  {
    return 5;
  }

  int** seqs = nullptr;
  size_t* lens = nullptr;
  size_t count = 0;
  int code = bukreev::readAll(std::cin, &seqs, &lens, count);
  if (code != 0)
  {
    return code;
  }

  if (count == 0)
  {
    return 6;
  }

  switch(trait)
  {
  case 1:
    std::cout << bukreev::size(lens, count) << '\n';
    break;

  case 3:
    std::cout << bukreev::maxln(lens, count) << '\n';
    break;

  case 5:
    std::cout << bukreev::minln(lens, count) << '\n';
    break;

  default:
    std::cout << "<NOT SUPPORT>\n";
    break;
  }

  for (size_t i = 0; i < count; i++)
  {
    delete[] seqs[i];
  }
  delete[] seqs;
  delete[] lens;
}

size_t bukreev::size(size_t* lens, size_t count)
{
  size_t res = 0;
  for (size_t i = 0; i < count; i++)
  {
    res += lens[i];
  }

  return res;
}

size_t bukreev::maxln(size_t* lens, size_t count)
{
  size_t res = lens[0];
  for (size_t i = 0; i < count; i++)
  {
    res = std::max(res, lens[i]);
  }

  return res;
}

size_t bukreev::minln(size_t* lens, size_t count)
{
  size_t res = lens[0];
  for (size_t i = 0; i < count; i++)
  {
    res = std::min(res, lens[i]);
  }

  return res;
}

int bukreev::getTrait(std::string traitName)
{
  if (traitName == "size")
  {
    return 1;
  }
  if (traitName == "median")
  {
    return 2;
  }
  if (traitName == "maxln")
  {
    return 3;
  }
  if (traitName == "maxseq")
  {
    return 4;
  }
  if (traitName == "minln")
  {
    return 5;
  }
  if (traitName == "minseq")
  {
    return 6;
  }
  if (traitName == "negative")
  {
    return 7;
  }
  if (traitName == "positive")
  {
    return 8;
  }
  if (traitName == "medianln")
  {
    return 9;
  }
  if (traitName == "empty")
  {
    return 10;
  }
  if (traitName == "sum-negative")
  {
    return 11;
  }
  if (traitName == "sum-positive")
  {
    return 12;
  }
  if (traitName == "average")
  {
    return 13;
  }
  if (traitName == "sigma")
  {
    return 14;
  }
  if (traitName == "dobsov")
  {
    return 15;
  }
  if (traitName == "all")
  {
    return 16;
  }
  return 0;
}

int bukreev::readAll(std::istream& in, int*** sequences, size_t** lenghts, size_t& count)
{
  size_t capacity = initialSize;
  int** seqs = nullptr;
  size_t* lens = nullptr;

  try
  {
    seqs = new int*[capacity];
    lens = new size_t[capacity];
  }
  catch (const std::bad_alloc& e)
  {
    return 1;
  }

  size_t size;
  for (size = 0; true; size++)
  {
    if (size >= capacity)
    {
      int** oldSeqs = seqs;
      size_t* oldLens = lens;
      try
      {
        growAll(&seqs, &lens, capacity);
      }
      catch (const std::bad_alloc& e)
      {
        delete[] oldSeqs;
        delete[] oldLens;

        for (size_t i = 0; i < capacity; i++)
        {
          if (seqs[i])
          {
            delete[] seqs[i];
          }
        }
        return 1;
      }
      delete[] oldSeqs;
      delete[] oldLens;
    }

    int code = readSequence(in, &seqs[size], lens[size]);
    if (code != 0 && code != 8)
    {
      delete[] seqs;
      delete[] lens;

      return code;
    }
    if (code == 8)
    {
      break;
    }
  }

  *sequences = seqs;
  *lenghts = lens;
  count = size;

  return 0;
}

void bukreev::growAll(int*** seqs, size_t** lens, size_t& capacity)
{
  constexpr double growRatio = 1.5;
  size_t newCapacity = capacity * growRatio;

  int** newSeqs = new int*[newCapacity];
  size_t* newLens = new size_t[newCapacity];

  for (size_t i = 0; i < capacity; i++)
  {
    newSeqs[i] = (*seqs)[i];
    newLens[i] = (*lens)[i];
  }

  *seqs = newSeqs;
  *lens = newLens;

  capacity = newCapacity;
}

int bukreev::readSequence(std::istream& in, int** seq, size_t& len)
{
  *seq = nullptr;

  size_t size = 0;
  in >> size;
  if (!in)
  {
    if (in.eof())
    {
      return 8;
    }
    else
    {
      return 2;
    }
  }
  if (size == 0)
  {
    return 0;
  }

  int* res = nullptr;
  try
  {
    res = new int[size];
  }
  catch (const std::bad_alloc& e)
  {
    return 1;
  }

  for (size_t i = 0; i < size && in; i++)
  {
    in >> res[i];
  }
  if (!in)
  {
    return 7;
  }

  *seq = res;
  len = size;
  return 0;
}
