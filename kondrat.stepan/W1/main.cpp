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

  int read_all(std::istream & input,
    int ** out_data, size_t & out_size, size_t & out_cap,
    size_t & out_total, size_t & out_negative, size_t & out_positive)
  {
    int * data = nullptr;
    size_t size = 0;
    size_t cap = 0;

    size_t total = 0;
    size_t negative = 0;
    size_t positive = 0;

    size_t len = 0;
    if (!(input >> len))
    {
      if (input.eof())
      {
        return 6;
      }
      return 2;
    }

    bool has_any_element = false;

    while (true)
    {
      for (size_t i = 0; i < len; ++i)
      {
        int x = 0;
        if (!(input >> x))
        {
          delete[] data;
          if (input.eof())
          {
            return 7;
          }
          return 2;
        }

        data = grow_array(data, &cap, size + 1, size);
        data[size] = x;
        ++size;

        ++total;
        has_any_element = true;

        if (x < 0)
        {
          ++negative;
        }
        else if (x > 0)
        {
          ++positive;
        }
      }

      if (!(input >> len))
      {
        if (input.eof())
        {
          break;
        }
        delete[] data;
        return 2;
      }
    }

    if (!has_any_element)
    {
      delete[] data;
      return 3;
    }

    *out_data = data;
    out_size = size;
    out_cap = cap;

    out_total = total;
    out_negative = negative;
    out_positive = positive;

    return 0;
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

  int * data = nullptr;
  size_t size = 0;
  size_t cap = 0;

  size_t total = 0;
  size_t negative = 0;
  size_t positive = 0;

  int code = 0;

  try
  {
    code = kondrat::read_all(std::cin, &data, size, cap, total, negative, positive);
  }
  catch (const std::bad_alloc &)
  {
    delete[] data;
    std::cerr << "Cannot allocate memory\n";
    return 1;
  }

  if (code != 0)
  {
    std::cerr << "Input error\n";
    delete[] data;
    return code;
  }

  if (kondrat::streq(trait, "size"))
  {
    std::cout << total << "\n";
  }
  else if (kondrat::streq(trait, "negative"))
  {
    std::cout << negative << "\n";
  }
  else if (kondrat::streq(trait, "positive"))
  {
    std::cout << positive << "\n";
  }

  delete[] data;
  return 0;
}
