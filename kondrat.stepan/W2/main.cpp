#include <iostream>
#include <fstream>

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

  int parse_args_files(int argc, char ** argv, const char ** trait, const char ** output, char *** inputs, size_t * input_count)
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
}


int main(int argc, char ** argv)
{}