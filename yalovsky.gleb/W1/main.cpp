#include <iostream>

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
    for (int i = 0; i < total_sequences; ++i)
    {
      if (sequences[i]->elements != nullptr)
      {
        delete[] sequences[i]->elements;
      }
      delete sequences[i];
    }
    delete[] sequences;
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

	void ProcessSize(const Sequence** sequences, int total_sequences)
  {
    int total = 0;
    for (int i = 0; i < total_sequences; ++i)
    {
      total += sequences[i]->size;
    }
    std::cout << total << std::endl;
  }

	void ProcessPositive(const Sequence** sequences, int total_sequences)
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

  void ProcessNegative(const Sequence** sequences, int total_sequences)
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

int main()
{
	return 0;
}
