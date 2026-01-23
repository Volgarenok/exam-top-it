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
  Sequence *newArr = new Sequence[newCap];
  for (std::size_t i = 0; i < st.count; ++i)
  {
    newArr[i] = st.seqs[i];
  }
  delete[] st.seqs;
  st.seqs = newArr;
  st.capacity = newCap;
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

  std::cout << "<NOT SUPPORT>\n";
  initStore(st);
  return 0;
}
