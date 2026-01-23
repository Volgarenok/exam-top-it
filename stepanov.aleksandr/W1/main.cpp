#include <iostream>

namespace stepanov {
  struct Line {
    int* data;
    size_t size;
  };

  Line* readInputs(std::istream& in, size_t& lines);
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
  void funcMedian(Line* data, size_t size, std::ostream& out);
  void funcMaxLn(Line* data, size_t size, std::ostream& out);
  void funcMaxSeq(Line* data, size_t size, std::ostream& out);
  void funcMinLn(Line* data, size_t size, std::ostream& out);
  void funcMinSeq(Line* data, size_t size, std::ostream& out);
  void funcNegative(Line* data, size_t size, std::ostream& out);
  void funcPositive(Line* data, size_t size, std::ostream& out);
  void funcMedianLn(Line* data, size_t size, std::ostream& out);
  void funcEmpty(Line* data, size_t size, std::ostream& out);
  void funcSumNegative(Line* data, size_t size, std::ostream& out);
  void funcSumPositive(Line* data, size_t size, std::ostream& out);
  void funcAverage(Line* data, size_t size, std::ostream& out);
  void funcSigma(Line* data, size_t size, std::ostream& out);
  void funcDobsov(Line* data, size_t size, std::ostream& out);

  const CharacteristicFunc characteristics[] = {
    {"size", funcSize},
    {"median", funcMedian},
    {"maxln", funcMaxLn},
    {"maxseq", funcMaxSeq},
    {"minln", funcMinLn},
    {"minseq", funcMinSeq},
    {"negative", funcNegative},
    {"positive", funcPositive},
    {"medianln", funcMedianLn},
    {"empty", funcEmpty},
    {"sumneg", funcSumNegative},
    {"sumpos", funcSumPositive},
    {"average", funcAverage},
    {"sigma", funcSigma},
    {"dobsov", funcDobsov},
  };
  const size_t characteristicsSize = sizeof(characteristics) / sizeof(characteristics[0]);
}

int main(int argc, char* argv[])
{
  if (argc != 2) {
    std::cerr << "incorrect arg count\n";
    return 4;
  }

  size_t lines = 0;
  stepanov::Line* inputs = nullptr;

  try {
    inputs = stepanov::readInputs(std::cin, lines);

    stepanov::cleanup(inputs, lines);
  } catch (const std::bad_alloc& e) {
    std::cerr << "bad alloc\n";
    return 1;
  } catch (const stepanov::ExitCodeException& e) {
    std::cerr << e.what() << '\n';
    return e.getExitCode();
  }

  if (strcmp(argv[1], "all") == 0) {
    for (size_t i = 0; i < stepanov::characteristicsSize; i++) {
      stepanov::characteristics[i].func(inputs, lines, std::cout);
    }
    return 0;
  }
  for (size_t i = 0; i < stepanov::characteristicsSize; i++) {
    if (strcmp(argv[1], stepanov::characteristics[i].name) == 0) {
      stepanov::characteristics[i].func(inputs, lines, std::cout);
      return 0;
    }
  }
  std::cout << "<NOT SUPPORT>\n";
  return 5;
}

stepanov::Line* stepanov::readInputs(std::istream& in, size_t& lines)
{
  const size_t step = 10;
  size_t capacity = 10;
  stepanov::Line* mem = new stepanov::Line[capacity];

  stepanov::Line line = stepanov::Line {nullptr, 0};
  try {
    line = stepanov::readLine(in);
  } catch (...) {
    delete[] mem;
    throw;
  }

  while (!in.eof()) {
    if (lines + 1 >= capacity) {
      stepanov::Line* new_mem = nullptr;
      try {
        new_mem = new stepanov::Line[capacity + step];
      } catch (const std::bad_alloc& e) {
        delete[] mem;
        throw;
      }
      capacity += step;
      for (size_t i = 0; i < lines; i++) {
        new_mem[i] = mem[i];
      }
      delete[] mem;
      mem = new_mem;
    }
    mem[lines] = line;
    try {
      line = stepanov::readLine(in);
    } catch (const std::bad_alloc) {
      stepanov::cleanup(mem, lines);
      throw;
    }
    lines++;
  }

  if (lines == 0) {
    delete[] mem;
    throw stepanov::ExitCodeException("input empty", 6);
  }

  return mem;
}

stepanov::Line stepanov::readLine(std::istream& in)
{
  size_t size = 0;
  in >> size;
  if (in.bad()) {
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
      throw stepanov::ExitCodeException("unexpected end of input", 7);
    }
    if (in.bad()) {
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

void stepanov::funcSize(Line* data, size_t size, std::ostream& out)
{
  size_t count = 0;
  for (size_t i = 0; i < size; i++) {
    count += data[i].size;
  }
  out << count << '\n';
}

void stepanov::funcMedian(Line* data, size_t size, std::ostream& out)
{
  size_t count = 0;
  for (size_t i = 0; i < size; i++) {
    count += data[i].size;
  }
  
}
