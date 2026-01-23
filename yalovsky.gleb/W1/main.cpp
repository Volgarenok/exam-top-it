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
    sequences = new Sequence*[capacity];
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
        Sequence** new_sequences = new Sequence*[new_capacity];
        for (int i = 0; i < total_sequences; ++i)
        {
          new_sequences[i] = sequences[i];
        }
        delete[] sequences;
        sequences = new_sequences;
        capacity = new_capacity;
      }

      Sequence* seq = new Sequence;
      seq->size = count;
      if (count > 0)
      {
        seq->elements = new int[count];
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
}

int main()
{
	return 0;
}
