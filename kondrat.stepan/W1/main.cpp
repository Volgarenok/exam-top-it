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
    return streq(s, "size");
  }
}

int main(int argc, char ** argv)
{
  if (argc != 2)
  {
    return 4;
  }

  const char * trait = argv[1];

  if (argc != 2)
  {
    std::cerr << "Invalid command line arguments\n";
    return 4;
  }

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
