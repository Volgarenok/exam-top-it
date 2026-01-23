#include <iostream>
#include <fstream>
#include <new>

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

  int parse_args_files(int argc, char ** argv,
    const char ** trait, const char ** output,
    char *** inputs, size_t * input_count)
  {
    if (argc < 4)
    {
      std::cerr << "Invalid command line arguments\n";
      return 4;
    }

    *trait = argv[1];
    *output = argv[2];

    if (!is_trait_in_list(*trait))
    {
      std::cerr << "Trait is not presented in the list\n";
      return 5;
    }

    *inputs = argv + 3;
    *input_count = static_cast< size_t >(argc - 3);

    return 0;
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

  bool open_output(std::ofstream & fout, const char * name)
  {
    fout.open(name);
    if (!fout)
    {
      std::cerr << "Cannot open output file\n";
      return false;
    }
    return true;
  }

  void write_sequence_line(std::ofstream & fout, const int * seq, size_t len)
  {
    if (len == 0)
    {
      fout << "\n";
      return;
    }

    fout << seq[0];
    for (size_t i = 1; i < len; ++i)
    {
      fout << ' ' << seq[i];
    }
    fout << "\n";
  }

  int process_input_file(const char * name,
    std::ofstream & fout,
    int ** data, size_t & size, size_t & cap,
    size_t & total, size_t & negative, size_t & positive,
    bool & has_any_element)
  {
    std::ifstream fin(name);
    if (!fin)
    {
      std::cerr << "Cannot open input file\n";
      return 11;
    }

    size_t len = 0;
    if (!(fin >> len))
    {
      if (fin.eof())
      {
        std::cerr << "Empty file\n";
        return 12;
      }
      std::cerr << "Cannot parse number\n";
      return 2;
    }

    while (true)
    {
      int * seq = nullptr;

      if (len > 0)
      {
        seq = new int[len];
        for (size_t i = 0; i < len; ++i)
        {
          if (!(fin >> seq[i]))
          {
            delete[] seq;
            if (fin.eof())
            {
              std::cerr << "Not enough elements\n";
              return 13;
            }
            std::cerr << "Cannot parse number\n";
            return 2;
          }
        }
      }

      write_sequence_line(fout, seq, len);

      for (size_t i = 0; i < len; ++i)
      {
        int x = seq[i];

        *data = grow_array(*data, &cap, size + 1, size);
        (*data)[size] = x;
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

      delete[] seq;

      if (!(fin >> len))
      {
        if (fin.eof())
        {
          break;
        }
        std::cerr << "Cannot parse number\n";
        return 2;
      }
    }

    return 0;
  }
}

int main(int argc, char ** argv)
{
  const char * trait = nullptr;
  const char * output = nullptr;
  char ** inputs = nullptr;
  size_t input_count = 0;

  int code = kondrat::parse_args_files(argc, argv, &trait, &output, &inputs, &input_count);
  if (code != 0)
  {
    return code;
  }

  std::ofstream fout;
  if (!kondrat::open_output(fout, output))
  {
    return 2;
  }

  int * data = nullptr;
  size_t size = 0;
  size_t cap = 0;

  size_t total = 0;
  size_t negative = 0;
  size_t positive = 0;

  bool has_any_element = false;

  int result = 0;

  try
  {
    for (size_t i = 0; i < input_count; ++i)
    {
      result = kondrat::process_input_file(inputs[i], fout,
        &data, size, cap,
        total, negative, positive,
        has_any_element);

      if (result != 0)
      {
        break;
      }
    }
  }
  catch (const std::bad_alloc &)
  {
    delete[] data;
    return 1;
  }

  fout.close();

  if (result != 0)
  {
    delete[] data;
    return result;
  }

  if (!has_any_element)
  {
    delete[] data;
    return 3;
  }

  if (!kondrat::is_supported_trait(trait))
  {
    std::cout << "<NOT SUPPORT>\n";
    delete[] data;
    return 0;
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
