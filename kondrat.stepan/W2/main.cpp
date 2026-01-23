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
}


int main(int argc, char ** argv)
{}