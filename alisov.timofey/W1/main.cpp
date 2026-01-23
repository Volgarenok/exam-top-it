#include <iostream>
#include <cstring>
#include <new>
#include <cstddef>

struct Sequence
{
  long long *data = nullptr;
  std::size_t size = 0;
};

struct Store
{
  Sequence *seqs = nullptr;
  std::size_t count = 0;
  std::size_t capacity = 0;
  std::size_t totalElements = 0;
};

static void initStore(Store &st)
{
  st.seqs = nullptr;
  st.count = 0;
  st.capacity = 0;
  st.totalElements = 0;
}

static int growStoreIfNeeded(Store &st)
{
  if (st.count < st.capacity)
  {
    return 0;
  }
  std::size_t newCap = (st.capacity == 0) ? 4 : st.capacity * 2;
  Sequence *newArr = new (std::nothrow) Sequence[newCap];
  if (!newArr)
  {
    return 1;
  }
  for (std::size_t i = 0; i < st.count; ++i)
  {
    newArr[i] = st.seqs[i];
  }
  delete[] st.seqs;
  st.seqs = newArr;
  st.capacity = newCap;
  return 0;
}

static int pushSequence(Store &st, const long long *data, std::size_t n)
{
  if (growStoreIfNeeded(st) != 0)
  {
    return 1;
  }
  long long *arr = nullptr;
  if (n > 0)
  {
    arr = new (std::nothrow) long long[n];
    if (!arr)
      return 1;
    for (std::size_t i = 0; i < n; ++i)
      arr[i] = data[i];
  }

  st.seqs[st.count].data = arr;
  st.seqs[st.count].size = n;
  st.count += 1;
  st.totalElements += n;
  return 0;
}

static void freeStore(Store &st)
{
  if (st.seqs)
  {
    for (std::size_t i = 0; i < st.count; ++i)
    {
      delete[] st.seqs[i].data;
    }
    delete[] st.seqs;
  }
  initStore(st);
}

static bool isTraitInAllowedList(const std::string &t)
{
  return t == "size" || t == "median" || t == "maxln" || t == "maxseq" || t == "minln" ||
         t == "minseq" || t == "negative" || t == "positive" || t == "medianln" || t == "empty" ||
         t == "sum-negative" || t == "sum-positive" || t == "average" || t == "sigma" ||
         t == "dobsov" || t == "all";
}

static int readAll(Store &st)
{
  bool readAnything = false;

  while (true)
  {
    long long nll;
    if (!(std::cin >> nll))
    {
      if (std::cin.eof())
      {
        if (!readAnything)
          return 6;
        break;
      }
      return 2;
    }
    readAnything = true;

    if (nll < 0)
      return 2;
    std::size_t n = static_cast< std::size_t >(nll);

    long long *tmp = nullptr;
    if (n > 0)
    {
      tmp = new (std::nothrow) long long[n];
      if (!tmp)
        return 1;

      for (std::size_t i = 0; i < n; ++i)
      {
        if (!(std::cin >> tmp[i]))
        {
          delete[] tmp;
          if (std::cin.eof())
            return 7;
          return 2;
        }
      }
    }

    int rc = pushSequence(st, tmp, n);
    delete[] tmp;
    if (rc != 0)
      return 1;
  }

  if (st.totalElements == 0)
    return 3;
  return 0;
}

static long long traitSize(const Store &st)
{
  return static_cast< long long >(st.totalElements);
}

static long long traitNegative(const Store &st)
{
  long long cnt = 0;
  for (std::size_t i = 0; i < st.count; ++i)
    for (std::size_t j = 0; j < st.seqs[i].size; ++j)
      if (st.seqs[i].data[j] < 0)
        ++cnt;
  return cnt;
}

static long long traitMaxLen(const Store &st)
{
  std::size_t mx = 0;
  for (std::size_t i = 0; i < st.count; ++i)
    if (st.seqs[i].size > mx)
      mx = st.seqs[i].size;
  return static_cast< long long >(mx);
}

int main(int argc, char **argv)
{
  if (argc != 2)
  {
    std::cerr << "Invalid command line argument\n";
    return 4;
  }
  std::string trait = argv[1];
  if (!isTraitInAllowedList(trait))
  {
    std::cerr << "Trait is not in the list\n";
    return 5;
  }

  Store st;
  initStore(st);

  int rc = readAll(st);
  if (rc != 0)
  {
    std::cerr << "Input error\n";
    freeStore(st);
    return rc;
  }

  if (trait == "size")
  {
    std::cout << traitSize(st) << "\n";
  }
  else if (trait == "negative")
  {
    std::cout << traitNegative(st) << "\n";
  }
  else if (trait == "maxln")
  {
    std::cout << traitMaxLen(st) << "\n";
  }
  else
  {
    std::cout << "<NOT SUPPORT>\n";
  }

  freeStore(st);
  return 0;
}
