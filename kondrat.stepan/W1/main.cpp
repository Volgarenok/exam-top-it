#include <cctype>
#include <cstdlib>
#include <cstddef>
#include <iostream>

namespace kondrat
{
  bool streq(const char * a, const char * b)
  {
    if (!a || !b)
    {
      return false;
    }

    while (*a && *b && (*a == *b))
    {
      ++a;
      ++b;
    }

    return (*a == '\0') && (*b == '\0');
  }

  bool is_trait_in_list(const char * s)
  {
    if (!s || s[0] == '\0')
    {
      return false;
    }

    const char * traits[] =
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

    const size_t n = sizeof(traits) / sizeof(traits[0]);

    bool ok = false;
    for (size_t i = 0; i < n; ++i)
    {
      ok = ok || streq(s, traits[i]);
    }

    return ok;
  }

  bool is_supported_trait(const char * s)
  {
    bool ok = false;
    ok = ok || streq(s, "size");
    ok = ok || streq(s, "negative");
    ok = ok || streq(s, "positive");
    return ok;
  }

  int * grow_array(int * data, size_t * cap, size_t need, size_t size)
  {
    if (need <= *cap)
    {
      return data;
    }

    size_t new_cap = (*cap == 0) ? 16 : *cap;
    while (new_cap < need)
    {
      new_cap *= 2;
    }

    int * new_data = new int[new_cap];

    for (size_t i = 0; i < size; ++i)
    {
      new_data[i] = data[i];
    }

    delete[] data;
    *cap = new_cap;
    return new_data;
  }
}

int main(int argc, char ** argv)
{
  if (argc != 2)
  {
    std::cerr << "Invalid command line arguments\n";
    return 4;
  }

    const char * trait = argv[1];


  if (!kondrat::is_trait_in_list(trait))
  {
    std::cerr << "Trait is not presented in the list\n";
    return 5;
  }

  if (!kondrat::is_supported_trait(trait))
  {
    std::cout << "<NOT SUPPORT>\n";
    return 0;
  }
}
