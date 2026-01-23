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

  int processInputAndCalculate(const char* trait, SequenceData* data);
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
    if (argc != 2) {
        std::cerr << "Неверное количество аргументов" << '\n';
        return 4;
    }

    char* trait = argv[1];

    if (std::cin.eof()) {
        std::cerr << "Ввод пуст" << '\n';
        return 6;
    }


    petrenko::SequenceData* data = petrenko::createSequenceData();
    if (data == nullptr) {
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
