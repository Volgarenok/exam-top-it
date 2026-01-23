#include <iostream>
#include <fstream>
#include <cstring>
#include <algorithm>
#include <cmath>
#include <new>

namespace samarin
{

const int ERR_MEMORY = 1;
const int ERR_BAD_NUM = 2;
const int ERR_ONLY_EMPTY = 3;
const int ERR_ARGS = 4;
const int ERR_BAD_TRAIT = 5;
// ERR_EMPTY_INPUT (6) заменяется на логику пустых файлов, но константу можно оставить или удалить
const int ERR_INCOMPLETE = 7;
const int ERR_FILE_OPEN = 11;
const int ERR_FILE_EMPTY = 12;
const int ERR_INCOMPLETE_FILE = 13;

struct SequencesData
{
  int** data;
  int* sizes;
  int count;
};

void exitWithError(int code);

void readAllFiles(int argc, char* argv[], SequencesData& data, int& errorCode, bool& hasElements);
void freeSequences(SequencesData data);
int getSumPositive(const SequencesData& data);
void printSequenceInfo(const SequencesData& data, bool findMax);
void writeOutputFile(const char* filename, const SequencesData& data);

void appendSequence(SequencesData& data, int n, int* elements) {
  if (data.count == 0) {
    data.data = new (std::nothrow) int*[1];
    data.sizes = new (std::nothrow) int[1];
    if (!data.data || !data.sizes) {
      delete[] data.data;
      delete[] data.sizes;
      exitWithError(ERR_MEMORY);
    }
  } else {
    int** new_data = new (std::nothrow) int*[data.count + 1];
    int* new_sizes = new (std::nothrow) int[data.count + 1];
    if (!new_data || !new_sizes) {
      delete[] new_data;
      delete[] new_sizes;
      exitWithError(ERR_MEMORY);
    }
    for (int i = 0; i < data.count; ++i) {
      new_data[i] = data.data[i];
      new_sizes[i] = data.sizes[i];
    }
    delete[] data.data;
    delete[] data.sizes;
    data.data = new_data;
    data.sizes = new_sizes;
  }
  data.data[data.count] = elements;
  data.sizes[data.count] = n;
  data.count++;
}

}

int main(int argc, char* argv[])
{
  using namespace samarin;

  // 1. Проверка аргументов: требуется минимум 4 аргумента (имя программы, trait, output, input1)
  if (argc < 4) {
    std::cerr << "Error: Invalid command line arguments" << std::endl;
    return ERR_ARGS;
  }

  const char* trait = argv[1];
  const char* outputFilename = argv[2];

  SequencesData data = {nullptr, nullptr, 0};
  int errorCode = 0;
  bool hasElements = false;

  // Чтение данных из всех указанных файлов
  readAllFiles(argc, argv, data, errorCode, hasElements);
  
  if (errorCode == 0 && !hasElements) {
    errorCode = ERR_ONLY_EMPTY;
  }

  bool is_supported = (strcmp(trait, "size") == 0 || strcmp(trait, "maxln") == 0 ||strcmp(trait, "sum-positive"));

  if (!is_supported) {
    std::cerr << "Error: Trait not supported" << std::endl;
    errorCode = ERR_BAD_TRAIT;
  } else {
    // Вычисление и вывод характеристики
    if (strcmp(trait, "sum-positive") == 0) {
      std::cout << getSumPositive(data) << std::endl;
    }
    else if (strcmp(trait, "maxln") == 0) {
      int maxLen = 0;
      for (int i = 0; i < data.count; ++i) {
        if (data.sizes[i] > maxLen) {
          maxLen = data.sizes[i];
        }
      }
      std::cout << maxLen << std::endl;
    }
    else if (strcmp(trait, "size") == 0) {
      // size - общее количество элементов во всех последовательностях
      int totalSize = 0;
      for (int i = 0; i < data.count; ++i) {
        totalSize += data.sizes[i];
      }
      std::cout << totalSize << std::endl;
    }
    else {
      std::cerr << "Error: Trait not supported" << std::endl;
    }
  }

  writeOutputFile(outputFilename, data);

  freeSequences(data);

  return errorCode;
}

namespace samarin
{

void exitWithError(int code)
{
  const char* msg = nullptr;
  switch (code) {
  case ERR_MEMORY:
    msg = "Error: Failed to allocate memory";
    break;
  case ERR_BAD_NUM:
    msg = "Error: Failed to recognize number";
    break;
  case ERR_ONLY_EMPTY:
    msg = "Error: No elements (only empty sequences)";
    break;
  case ERR_ARGS:
    msg = "Error: Invalid command line arguments";
    break;
  case ERR_BAD_TRAIT:
    msg = "Error: Trait not supported";
    break;
  case ERR_FILE_OPEN:
    msg = "Error: Failed to open file";
    break;
  case ERR_FILE_EMPTY:
    msg = "Error: File is empty";
    break;
  case ERR_INCOMPLETE_FILE:
    msg = "Error: Incomplete sequence in file";
    break;
  }
  if (msg) {
    std::cerr << msg << std::endl;
  }
  exit(code);
}

// Чтение всех файлов и накопление данных в структуре data
void readAllFiles(int argc, char* argv[], SequencesData& data, int& errorCode, bool& hasElements)
{
  // Проходим по всем аргументам, начиная с индекса 3 (первый входной файл)
  for (int i = 3; i < argc; ++i) {
    const char* filename = argv[i];
    std::ifstream inFile(filename);

    // Code 11: если хотя бы один файл не удалось открыть
    if (!inFile.is_open()) {
      if (errorCode == 0) errorCode = ERR_FILE_OPEN;
      continue; // Пропускаем этот файл, идем к следующему
    }

    // Code 12: если хотя бы один из файлов пуст
    // Проверяем, есть ли что-то в файле
    inFile.peek();
    if (inFile.eof()) {
      if (errorCode == 0) errorCode = ERR_FILE_EMPTY;
      inFile.close();
      continue;
    }

    // Чтение последовательностей из текущего файла
    while (true) {
      int n;
      inFile >> n;

      if (inFile.fail()) {
        if (inFile.eof()) {
          // Достигли EOF внутри файла между последовательностями - это нормально для данного файла
          break; 
        } else {
          // Code 2: если при считывании не удалось распознать число
          delete[] data.data; // Очищаем уже прочитанное, так как это фатальная ошибка ввода
          delete[] data.sizes;
          exitWithError(ERR_BAD_NUM);
        }
      }

      if (n < 0) {
        // Отрицательная длина - ошибка формата
        delete[] data.data;
        delete[] data.sizes;
        exitWithError(ERR_BAD_NUM);
      }

      // Выделяем память под элементы
      int* current_sequence = new (std::nothrow) int[n];
      if (n > 0 && !current_sequence) {
        delete[] data.data; // data.data тут не совсем корректно чистить, т.к. это массив указателей, но при выходе с ошибкой это ок
        // Более правильный подход - это отдельная очистка, но exitWithError все равно сделает exit
        // Лучше сначала освободить текущий
        delete[] current_sequence;
        exitWithError(ERR_MEMORY);
      }

      // Чтение элементов
      bool incomplete = false;
      for (int j = 0; j < n; ++j) {
        inFile >> current_sequence[j];
        if (inFile.fail()) {
          incomplete = true;
          break;
        }
      }

      if (incomplete) {
        delete[] current_sequence;
        // Code 13: если ввод закончился, а элементов последовательности недостаточно
        if (inFile.eof()) {
            if (errorCode == 0 || errorCode == ERR_FILE_EMPTY) errorCode = ERR_INCOMPLETE_FILE;
        } else {
            // Code 2: не удалось распознать элемент
            delete[] data.data;
            delete[] data.sizes;
            exitWithError(ERR_BAD_NUM);
        }
        break; // Прерываем чтение этого файла
      }

      // Если все хорошо, добавляем в общую структуру
      appendSequence(data, n, current_sequence);
      if (n > 0) hasElements = true;
    }
    inFile.close();
  }
}

void freeSequences(SequencesData data)
{
  if (data.data) {
    for (int i = 0; i < data.count; ++i) {
      delete[] data.data[i];
    }
    delete[] data.data;
  }
  if (data.sizes) {
    delete[] data.sizes;
  }
}

  int getSumPositive(const SequencesData& data)
{
  int sum = 0;
  for (int i = 0; i < data.count; ++i) {
    for (int j = 0; j < data.sizes[i]; ++j) {
      if (data.data[i][j] > 0) {
        sum += data.data[i][j];
      }
    }
  }
  return sum;
}

  void printSequenceInfo(const SequencesData& data, bool findMax)
{
  if (data.count == 0) return;
  int targetIdx = 0;
  for (int i = 1; i < data.count; ++i) {
    bool cond = findMax ? (data.sizes[i] > data.sizes[targetIdx]) : (data.sizes[i] < data.sizes[targetIdx]);
    if (cond) targetIdx = i;
  }
  std::cout << data.sizes[targetIdx];
  for (int j = 0; j < data.sizes[targetIdx]; ++j) {
    std::cout << " " << data.data[targetIdx][j];
  }
  std::cout << "\n";
}

  void writeOutputFile(const char* filename, const SequencesData& data)
{
  std::ofstream outFile(filename);
  if (!outFile.is_open()) {
    // Если не удалось создать выходной файл - это проблема, но стандартного кода нет.
    // Можно вывести в cerr, но программа должна продолжить работу по коду возврата.
    std::cerr << "Warning: Could not open output file for writing." << std::endl;
    return;
  }

  for (int i = 0; i < data.count; ++i) {
    // Каждая последовательность на отдельной строке
    // Сначала размер
    outFile << data.sizes[i];
    // Затем элементы
    for (int j = 0; j < data.sizes[i]; ++j) {
      outFile << " " << data.data[i][j];
    }
    outFile << "\n";
  }
  outFile.close();
}

}