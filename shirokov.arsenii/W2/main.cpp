#include <iostream>
#include <new>
#include <cstring>
#include <fstream>

void expand_lengths(size_t **lengths, size_t s, size_t &cap)
{
  size_t newCap = (cap == 0) ? 1 : cap * 2;
  size_t *tmp = new size_t[newCap];
  if (*lengths != nullptr)
  {
    for (size_t i = 0; i < s; ++i)
    {
      tmp[i] = (*lengths)[i];
    }
    delete[] *lengths;
  }
  *lengths = tmp;
  cap = newCap;
}

void expand(int ***massive, size_t s, size_t &cap)
{
  size_t newCap = (cap == 0) ? 1 : cap * 2;
  int **tmp = new int *[newCap];
  if (*massive != nullptr)
  {
    for (size_t i = 0; i < s; ++i)
    {
      tmp[i] = (*massive)[i];
    }
    delete[] *massive;
  }
  *massive = tmp;
  cap = newCap;
}

int main(int argc, char **argv)
{
  if (argc < 4)
  {
    std::cerr << "Invalid number of arguments\n";
    return 4;
  }
  size_t n = 0;
  int **sequences = nullptr;
  size_t *lengths = nullptr;
  size_t size = 0;
  size_t capacity = 0;
  bool hasInput = false;

  for (size_t k = 3; k < static_cast<size_t>(argc); ++k)
  {
    hasInput = true;
    std::ifstream in(argv[k]);
    if (!in.is_open())
    {
      std::cerr << "Failed to open file\n";
      for (size_t i = 0; i < size; ++i)
      {
        delete[] sequences[i];
      }
      delete[] sequences;
      delete[] lengths;
      return 11;
    }
    
    if (in.peek() == std::ifstream::traits_type::eof())
    {
      std::cerr << "Empty file\n";
      for (size_t i = 0; i < size; ++i)
      {
        delete[] sequences[i];
      }
      delete[] sequences;
      delete[] lengths;
      return 12;
    }
    
    in >> n;
    if (in.fail())
    {
      std::cerr << "Failed to read file\n";
      for (size_t i = 0; i < size; ++i)
      {
        delete[] sequences[i];
      }
      delete[] sequences;
      delete[] lengths;
      return 2;
    }
    int *sqn = nullptr;
    try
    {
      sqn = new int[n];
    }
    catch (const std::bad_alloc &)
    {
      std::cerr << "Bad alloc\n";
      for (size_t i = 0; i < size; ++i)
      {
        delete[] sequences[i];
      }
      delete[] sequences;
      delete[] lengths;
      return 1;
    }
    for (size_t i = 0; i < n; ++i)
    {
      if (!(in >> sqn[i]))
      {
        delete[] sqn;
        for (size_t j = 0; j < size; ++j)
        {
          delete[] sequences[j];
        }
        delete[] sequences;
        delete[] lengths;
        if (in.eof())
        {
          std::cerr << "Insufficient elements in sequence\n";
          return 13;
        }
        else
        {
          std::cerr << "Failed to read number\n";
          return 2;
        }
      }
    }

    if (size >= capacity)
    {
      size_t oldCap = capacity;
      try
      {
        expand(&sequences, size, capacity);
        expand_lengths(&lengths, size, oldCap);
      }
      catch (const std::bad_alloc &)
      {
        std::cerr << "Bad alloc\n";
        delete[] sqn;
        for (size_t i = 0; i < size; ++i)
        {
          delete[] sequences[i];
        }
        delete[] sequences;
        delete[] lengths;
        return 1;
      }
    }
    sequences[size] = sqn;
    lengths[size] = n;
    size++;
  }

  if (!hasInput)
  {
    std::cerr << "Empty input\n";
    return 6;
  }

  size_t totalElements = 0;
  for (size_t i = 0; i < size; ++i)
  {
    totalElements += lengths[i];
  }
  if (totalElements == 0)
  {
    std::cerr << "No elements in sequences\n";
    for (size_t i = 0; i < size; ++i)
    {
      delete[] sequences[i];
    }
    delete[] sequences;
    delete[] lengths;
    return 3;
  }

  std::ofstream out(argv[2]);
  if (!out.is_open())
  {
    std::cerr << "Failed to open output file\n";
    for (size_t i = 0; i < size; ++i)
    {
      delete[] sequences[i];
    }
    delete[] sequences;
    delete[] lengths;
    return 11;
  }

  for (size_t i = 0; i < size; ++i)
  {
    for (size_t j = 0; j < lengths[i]; ++j)
    {
      out << sequences[i][j];
      if (j < lengths[i] - 1)
        out << " ";
    }
    out << "\n";
  }
  if (std::strcmp(argv[1], "size") == 0)
  {
    std::cout << totalElements << "\n";
  }
  else if (std::strcmp(argv[1], "maxln") == 0)
  {
    size_t maxLen = 0;
    for (size_t i = 0; i < size; ++i)
    {
      if (lengths[i] > maxLen)
      {
        maxLen = lengths[i];
      }
    }
    std::cout << maxLen << "\n";
  }
  else if (std::strcmp(argv[1], "empty") == 0)
  {
    size_t emptyCount = 0;
    for (size_t i = 0; i < size; ++i)
    {
      if (lengths[i] == 0)
      {
        emptyCount++;
      }
    }
    std::cout << emptyCount << "\n";
  }
  else if (std::strcmp(argv[1], "minln") == 0)
  {
    size_t minLen = lengths[0];
    for (size_t i = 1; i < size; ++i)
    {
      if (lengths[i] < minLen)
      {
        minLen = lengths[i];
      }
    }
    std::cout << minLen << "\n";
  }
  else if (std::strcmp(argv[1], "negative") == 0)
  {
    size_t negCount = 0;
    for (size_t i = 0; i < size; ++i)
    {
      for (size_t j = 0; j < lengths[i]; ++j)
      {
        if (sequences[i][j] < 0) negCount++;
      }
    }
    std::cout << negCount << "\n";
  }
  else if (std::strcmp(argv[1], "positive") == 0)
  {
    size_t posCount = 0;
    for (size_t i = 0; i < size; ++i)
    {
      for (size_t j = 0; j < lengths[i]; ++j)
      {
        if (sequences[i][j] > 0) posCount++;
      }
    }
    std::cout << posCount << "\n";
  }
  else
  {
    const char *validTraits[] = {"size",     "median",   "maxln",    "maxseq", "minln",        "minseq",
                                 "negative", "positive", "medianln", "empty",  "sum-negative", "sum-positive",
                                 "average",  "sigma",    "dobsov",   "all"};
    bool found = false;
    for (size_t i = 0; i < 16; ++i)
    {
      if (std::strcmp(argv[1], validTraits[i]) == 0)
      {
        found = true;
        break;
      }
    }
    if (found)
    {
      std::cout << "<NOT SUPPORT>\n";
    }
    else
    {
      std::cerr << "Invalid trait\n";
      for (size_t i = 0; i < size; ++i)
      {
        delete[] sequences[i];
      }
      delete[] sequences;
      delete[] lengths;
      return 5;
    }
  }

  for (size_t i = 0; i < size; ++i)
  {
    delete[] sequences[i];
  }
  delete[] sequences;
  delete[] lengths;

  return 0;
}
