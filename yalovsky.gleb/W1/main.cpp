#include <iostream>
#include <new>

namespace yalovsky
{
  struct Sequence
  {
    int* elements;
    int size;
  };

  void ReadSequences(Sequence**& sequences, int& total_sequences)
  {
    const int initial_capacity = 4;
    int capacity = initial_capacity;
    try
    {
      sequences = new Sequence*[capacity];
    }
    catch (const std::bad_alloc&)
    {
      std::exit(1);
    }
    total_sequences = 0;

    int count = 0;
    while (std::cin >> count)
    {
      if (count < 0)
      {
        std::cerr << "Error reading number" << std::endl;
        std::exit(2);
      }

      if (total_sequences >= capacity)
      {
        const int new_capacity = capacity * 2;
        Sequence** new_sequences = nullptr;
        try
        {
          new_sequences = new Sequence*[new_capacity];
        }
        catch (const std::bad_alloc&)
        {
          for (int i = 0; i < total_sequences; ++i)
          {
            delete[] sequences[i]->elements;
            delete sequences[i];
          }
          delete[] sequences;
          std::exit(1);
        }
        for (int i = 0; i < total_sequences; ++i)
        {
          new_sequences[i] = sequences[i];
        }
        delete[] sequences;
        sequences = new_sequences;
        capacity = new_capacity;
      }

      Sequence* seq = nullptr;
      try
      {
        seq = new Sequence;
      }
      catch (const std::bad_alloc&)
      {
        for (int i = 0; i < total_sequences; ++i)
        {
          delete[] sequences[i]->elements;
          delete sequences[i];
        }
        delete[] sequences;
        std::exit(1);
      }

      seq->size = count;
      if (count > 0)
      {
        try
        {
          seq->elements = new int[count];
        }
        catch (const std::bad_alloc&)
        {
          for (int i = 0; i < total_sequences; ++i)
          {
            delete[] sequences[i]->elements;
            delete sequences[i];
          }
          delete sequences;
          delete[] sequences;
          std::exit(1);
        }
        for (int i = 0; i < count; ++i)
        {
          int value = 0;
          if (!(std::cin >> value))
          {
            std::cerr << "Error reading number" << std::endl;
            std::exit(2);
          }
          seq->elements[i] = value;
        }
      }
      else
      {
        seq->elements = nullptr;
      }

      sequences[total_sequences] = seq;
      ++total_sequences;
    }

    if (!std::cin.eof())
    {
      std::cerr << "Error reading number" << std::endl;
      std::exit(2);
    }
  }

  void FreeSequences(Sequence** sequences, int total_sequences)
  {
    if (sequences != nullptr)
    {
      for (int i = 0; i < total_sequences; ++i)
      {
        if (sequences[i] != nullptr)
        {
          if (sequences[i]->elements != nullptr)
          {
            delete[] sequences[i]->elements;
          }
          delete sequences[i];
        }
      }
      delete[] sequences;
    }
  }

  bool IsTraitSupported(const char* trait)
  {
    if (trait == nullptr)
    {
      return false;
    }

    const bool is_size = (trait[0] == 's' && trait[1] == 'i' && trait[2] == 'z' &&
                          trait[3] == 'e' && trait[4] == '\0');
    const bool is_positive = (trait[0] == 'p' && trait[1] == 'o' && trait[2] == 's' &&
                              trait[3] == 'i' && trait[4] == 't' && trait[5] == 'i' &&
                              trait[6] == 'v' && trait[7] == 'e' && trait[8] == '\0');
    const bool is_negative = (trait[0] == 'n' && trait[1] == 'e' && trait[2] == 'g' &&
                              trait[3] == 'a' && trait[4] == 't' && trait[5] == 'i' &&
                              trait[6] == 'v' && trait[7] == 'e' && trait[8] == '\0');

    return is_size || is_positive || is_negative;
  }

  void ProcessSize(Sequence** sequences, int total_sequences)
  {
    int total = 0;
    for (int i = 0; i < total_sequences; ++i)
    {
      total += sequences[i]->size;
    }
    std::cout << total << std::endl;
  }

  void ProcessPositive(Sequence** sequences, int total_sequences)
  {
    int count = 0;
    for (int i = 0; i < total_sequences; ++i)
    {
      for (int j = 0; j < sequences[i]->size; ++j)
      {
        if (sequences[i]->elements[j] > 0)
        {
          ++count;
        }
      }
    }
    std::cout << count << std::endl;
  }

  void ProcessNegative(Sequence** sequences, int total_sequences)
  {
    int count = 0;
    for (int i = 0; i < total_sequences; ++i)
    {
      for (int j = 0; j < sequences[i]->size; ++j)
      {
        if (sequences[i]->elements[j] < 0)
        {
          ++count;
        }
      }
    }
    std::cout << count << std::endl;
  }

  void ProcessUnsupported()
  {
    std::cout << "<NOT SUPPORT>" << std::endl;
  }
}

int main(int argc, char* argv[])
{
  if (argc != 2)
  {
    std::cerr << "Usage: " << argv[0] << " <trait>" << std::endl;
    std::exit(4);
  }

  const char* trait = argv[1];
  if (!yalovsky::IsTraitSupported(trait))
  {
    yalovsky::ProcessUnsupported();
    std::exit(5);
  }

  yalovsky::Sequence** sequences = nullptr;
  int total_sequences = 0;
  yalovsky::ReadSequences(sequences, total_sequences);

  if (total_sequences == 0)
  {
    std::cerr << "No data provided" << std::endl;
    std::exit(6);
  }

  bool has_any_element = false;
  for (int i = 0; i < total_sequences; ++i)
  {
    if (sequences[i]->size > 0)
    {
      has_any_element = true;
      break;
    }
  }

  if (!has_any_element)
  {
    std::cerr << "No data provided" << std::endl;
    std::exit(3);
  }

  if (trait[0] == 's' && trait[1] == 'i' && trait[2] == 'z' && trait[3] == 'e')
  {
    yalovsky::ProcessSize(sequences, total_sequences);
  }
  else if (trait[0] == 'p' && trait[1] == 'o' && trait[2] == 's' && trait[3] == 'i' &&
           trait[4] == 't' && trait[5] == 'i' && trait[6] == 'v' && trait[7] == 'e')
  {
    yalovsky::ProcessPositive(sequences, total_sequences);
  }
  else if (trait[0] == 'n' && trait[1] == 'e' && trait[2] == 'g' && trait[3] == 'a' &&
           trait[4] == 't' && trait[5] == 'i' && trait[6] == 'v' && trait[7] == 'e')
  {
    yalovsky::ProcessNegative(sequences, total_sequences);
  }

  yalovsky::FreeSequences(sequences, total_sequences);
  return 0;
}
