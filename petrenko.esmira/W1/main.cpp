#include <iostream>

namespace petrenko
{
  struct SequenceData {
    int** sequences;
    int* seqSizes;
    int totalSequences;
    int totalElements;
    int* allElements;
  };

  SequenceData* createSequenceData()
  {
    SequenceData* data = new SequenceData;
    data->sequences = nullptr;
    data->seqSizes = nullptr;
    data->totalSequences = 0;
    data->totalElements = 0;
    data->allElements = nullptr;
    return data;
  }

  bool addSequence(SequenceData* data, int* sequence, int size)
  {
    int** newSequences = new int*[data->totalSequences + 1];
    int* newSizes = new int[data->totalSequences + 1];

    for (int i = 0; i < data->totalSequences; i++)
    {
      newSequences[i] = data->sequences[i];
      newSizes[i] = data->seqSizes[i];
    }

    newSequences[data->totalSequences] = sequence;
    newSizes[data->totalSequences] = size;
    if (data->sequences != nullptr)
    {
      delete[] data->sequences;
    }
    if (data->seqSizes != nullptr)
    {
      delete[] data->seqSizes;
    }

    data->sequences = newSequences;
    data->seqSizes = newSizes;
    data->totalSequences++;
    data->totalElements += size;

    return true;
  }

  bool createAllElementsArray(SequenceData* data)
  {
    if (data->totalElements == 0)
    {
      return true;
    }
    data->allElements = new int[data->totalElements];
    if (data->allElements == nullptr)
    {
      return false;
    }
    int idx = 0;
    for (int i = 0; i < data->totalSequences; i++)
    {
      for (int j = 0; j < data->seqSizes[i]; j++)
      {
        data->allElements[idx++] = data->sequences[i][j];
      }
    }
    return true;
  }

  int size(const SequenceData* data);
  int median();
  int maxln();
  int maxseq;
  int minln();
  int minseq();
  int negative();
  int positive();
  int medianln();
  int empty();
  int sum-negative();
  int sum-positive();
  int average();
  int sigma();
  int dobsov();
  int all();

  int processInputAndCalculate(const char* trait, SequenceData* data)
  {
    while (!std::cin.eof())
    {
      int size;
      if (!(std::cin >> size))
      {
        if (std::cin.eof())
        {
          break;
        }
        return 2;
      }

      if (size < 0)
      {
        return 2;
      }

      int* newSeq = new int[size];

      for (int i = 0; i < size; i++)
      {
        if (!(std::cin >> newSeq[i]))
        {
          delete[] newSeq;
          return 2;
        }
      }
      if (!addSequence(data, newSeq, size))
      {
        delete[] newSeq;
        return 1;
      }
    }

    if (data->totalElements == 0 && data->totalSequences > 0)
    {
      bool allEmpty = true;
      for (int i = 0; i < data->totalSequences; i++)
      {
        if (data->seqSizes[i] > 0)
        {
          allEmpty = false;
          break;
        }
      }
      if (allEmpty)
      {
        return 3;
      }
    }
    else if (data->totalSequences == 0)
    {
      return 6;
    }

    if (!createAllElementsArray(data))
    {
      return 1;
    }

    // считает в зависимости от trait
    return 0;
  }

  void deleteSequenceData(SequenceData* data)
  {
    if (data == nullptr)
    {
      return;
    }

    if (data->sequences != nullptr)
    {
      for (int i = 0; i < data->totalSequences; i++)
      {
        if (data->sequences[i] != nullptr)
        {
          delete[] data->sequences[i];
        }
      }
      delete[] data->sequences;
    }
    if (data->seqSizes != nullptr)
    {
      delete[] data->seqSizes;
    }

    if (data->allElements != nullptr)
    {
      delete[] data->allElements;
    }
    delete data;
  }
}


int main(int argc, char* argv[]) {
    if (argc != 2)
    {
      std::cerr << "Неверное количество аргументов" << '\n';
      return 4;
    }

    char* trait = argv[1];

    if (std::cin.eof())
    {
      std::cerr << "Ввод пуст" << '\n';
      return 6;
    }


    petrenko::SequenceData* data = petrenko::createSequenceData();
    if (data == nullptr)
    {
      std::cerr << "Ошибка выделения памяти" << '\n';
      return 1;
    }

    int result = petrenko::processInputAndCalculate(trait, data);

    if (result != 0) {
      if (result == 1)
      {
        std::cerr << "Ошибка выделения памяти" << '\n';
      }
      else if (result == 2)
      {
        std::cerr << "Ошибка при чтении числа" << '\n';
      }
      else if (result == 3)
      {
        std::cerr << "Нет ни одного элемента" << '\n';
      }
      else if (result == 5)
      {
        std::cout << "<NOT SUPPORT>" << '\n';
      }
      else if (result == 6)
      {
        std::cerr << "Ввод пуст" << '\n';
      }
      petrenko::deleteSequenceData(data);
      return result;
    }
    petrenko::deleteSequenceData(data);
    return 0;
}
