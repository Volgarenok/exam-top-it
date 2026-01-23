#include <cstring>
#include <fstream>
#include <iostream>

namespace stepanov {
  struct Line {
    int* data;
    size_t size;
  };

  Line* readInputs(const char** inputFiles, const size_t inputFilesCount, size_t& lines);
  void printInputs(std::ostream& out, Line* lines, size_t linesCount);
  Line readLine(std::istream& in);
  void cleanup(Line* lines, size_t linesCount);

  class ExitCodeException : public std::runtime_error {
    int exitCode;

  public:
    ExitCodeException(const char* msg, int code):
      std::runtime_error(msg),
      exitCode(code)
    {
    }
    int getExitCode() const
    {
      return exitCode;
    }
  };

  struct CharacteristicFunc {
    const char* name;
    void (*func)(Line*, size_t, std::ostream&);
  };

  void funcSize(Line* data, size_t size, std::ostream& out);
  void funcEmpty(Line* data, size_t size, std::ostream& out);
  void funcDobsov(Line* data, size_t size, std::ostream& out);
  void funcNegative(Line* data, size_t size, std::ostream& out);
  void funcPositive(Line* data, size_t size, std::ostream& out);
  void funcSumNegative(Line* data, size_t size, std::ostream& out);
  void funcSumPositive(Line* data, size_t size, std::ostream& out);

  const CharacteristicFunc characteristics[] = {
      {"size", funcSize},
      {"empty", funcEmpty},
      {"dobsov", funcDobsov},
      {"negative", funcNegative},
      {"positive", funcPositive},
      {"sum-negative", funcSumNegative},
      {"sum-positive", funcSumPositive},
  };
  const size_t characteristicsSize = sizeof(characteristics) / sizeof(characteristics[0]);
}

int main(int argc, char* argv[])
{
  if (argc < 4) {
    std::cerr << "incorrect arg count\n";
    return 4;
  }
  const char** inputFiles = new const char*[argc - 3];
  for (int i = 3; i < argc; i++) {
    inputFiles[i - 3] = argv[i];
  }

  size_t lines = 0;
  stepanov::Line* inputs = nullptr;

  try {
    inputs = stepanov::readInputs(inputFiles, argc - 3, lines);
  } catch (const std::bad_alloc& e) {
    std::cerr << "bad alloc\n";
    delete[] inputFiles;
    return 1;
  } catch (const stepanov::ExitCodeException& e) {
    std::cerr << e.what() << '\n';
    delete[] inputFiles;
    return e.getExitCode();
  }

  int exitCode = 0;
  if (strcmp(argv[1], "all") == 0) {
    for (size_t i = 0; i < stepanov::characteristicsSize; i++) {
      stepanov::characteristics[i].func(inputs, lines, std::cout);
    }
  } else {
    bool found = false;
    for (size_t i = 0; i < stepanov::characteristicsSize; i++) {
      if (strcmp(argv[1], stepanov::characteristics[i].name) == 0) {
        stepanov::characteristics[i].func(inputs, lines, std::cout);
        found = true;
        break;
      }
    }
    if (!found) {
      std::cerr << "<NOT SUPPORT>\n";
      exitCode = 5;
    }
  }

  std::ofstream out(argv[2]);
  if (!out.is_open()) {
    exitCode = 11;
  } else {
    stepanov::printInputs(out, inputs, lines);
  }
  stepanov::cleanup(inputs, lines);
  delete[] inputFiles;
  return exitCode;
}

stepanov::Line* stepanov::readInputs(const char** inputFiles, const size_t inputFilesCount, size_t& lines)
{
  const size_t step = 10;
  size_t capacity = 10;
  stepanov::Line* mem = new stepanov::Line[capacity];
  bool hasNonEmptyLine = false;

  for (size_t currentFile = 0; currentFile < inputFilesCount; currentFile++) {
    std::ifstream in(inputFiles[currentFile]);
    if (!in.is_open()) {
      stepanov::cleanup(mem, lines);
      throw stepanov::ExitCodeException("cannot open file", 11);
    }

    if (in.peek() == EOF) {
      stepanov::cleanup(mem, lines);
      throw stepanov::ExitCodeException("file empty", 12);
    }

    while (in.peek() != EOF) {
      if (lines >= capacity) {
        stepanov::Line* new_mem = nullptr;
        try {
          new_mem = new stepanov::Line[capacity + step];
        } catch (const std::bad_alloc& e) {
          stepanov::cleanup(mem, lines);
          throw;
        }
        capacity += step;
        for (size_t i = 0; i < lines; i++) {
          new_mem[i] = mem[i];
        }
        delete[] mem;
        mem = new_mem;
      }

      stepanov::Line line = {nullptr, 0};
      try {
        line = stepanov::readLine(in);
      } catch (...) {
        stepanov::cleanup(mem, lines);
        throw;
      }

      mem[lines] = line;
      lines++;
      if (line.size > 0) {
        hasNonEmptyLine = true;
      }
    }
  }

  if (lines > 0 && !hasNonEmptyLine) {
    stepanov::cleanup(mem, lines);
    throw stepanov::ExitCodeException("all lines empty", 3);
  }

  return mem;
}

stepanov::Line stepanov::readLine(std::istream& in)
{
  size_t size = 0;
  in >> size;
  if (in.fail()) {
    throw stepanov::ExitCodeException("bad number", 2);
  }

  stepanov::Line line = stepanov::Line {nullptr, size};
  try {
    line.data = new int[line.size];
  } catch (const std::bad_alloc& e) {
    throw;
  }

  for (size_t i = 0; i < size; i++) {
    in >> line.data[i];
    if (in.eof()) {
      delete[] line.data;
      throw stepanov::ExitCodeException("unexpected end of input", 13);
    }
    if (in.fail()) {
      delete[] line.data;
      throw stepanov::ExitCodeException("bad number", 2);
    }
  }
  return line;
}

void stepanov::cleanup(Line* lines, size_t linesCount)
{
  if (lines == nullptr) {
    return;
  }

  for (size_t i = 0; i < linesCount; i++) {
    delete[] lines[i].data;
  }
  delete[] lines;
}

void stepanov::printInputs(std::ostream& out, Line* lines, size_t linesCount)
{
  for (size_t i = 0; i < linesCount; i++) {
    out << lines[i].size << ' ';
    for (size_t j = 0; j < lines[i].size; j++) {
      out << lines[i].data[j];
      if (j < lines[i].size - 1) {
        out << ' ';
      }
    }
    out << '\n';
  }
}

void stepanov::funcSize(Line* data, size_t size, std::ostream& out)
{
  size_t count = 0;
  for (size_t i = 0; i < size; i++) {
    count += data[i].size;
  }
  out << count << '\n';
}

void stepanov::funcEmpty(Line* data, size_t size, std::ostream& out)
{
  size_t count = 0;
  for (size_t i = 0; i < size; i++) {
    if (data[i].size == 0) {
      count++;
    }
  }
  out << count << '\n';
}

void stepanov::funcDobsov(Line* data, size_t size, std::ostream& out)
{
  size_t count = 0;
  for (size_t i = 0; i < size; i++) {
    long long sum = 0;
    for (size_t j = 0; j < data[i].size; j++) {
      sum += data[i].data[j];
    }
    if (sum < 61) {
      count++;
    }
  }
  out << count << '\n';
}

void stepanov::funcNegative(Line* data, size_t size, std::ostream& out)
{
  size_t count = 0;
  for (size_t i = 0; i < size; i++) {
    for (size_t j = 0; j < data[i].size; j++) {
      if (data[i].data[j] < 0) {
        count++;
      }
    }
  }
  out << count << '\n';
}

void stepanov::funcPositive(Line* data, size_t size, std::ostream& out)
{
  size_t count = 0;
  for (size_t i = 0; i < size; i++) {
    for (size_t j = 0; j < data[i].size; j++) {
      if (data[i].data[j] > 0) {
        count++;
      }
    }
  }
  out << count << '\n';
}

void stepanov::funcSumNegative(Line* data, size_t size, std::ostream& out)
{
  long long sum = 0;
  for (size_t i = 0; i < size; i++) {
    for (size_t j = 0; j < data[i].size; j++) {
      if (data[i].data[j] < 0) {
        sum += data[i].data[j];
      }
    }
  }
  out << sum << '\n';
}

void stepanov::funcSumPositive(Line* data, size_t size, std::ostream& out)
{
  long long sum = 0;
  for (size_t i = 0; i < size; i++) {
    for (size_t j = 0; j < data[i].size; j++) {
      if (data[i].data[j] > 0) {
        sum += data[i].data[j];
      }
    }
  }
  out << sum << '\n';
}
