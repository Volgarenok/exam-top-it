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
}

int main(int argc, char* argv[])
{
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
  return 0;
}

stepanov::Line* readInputs(std::istream& in, size_t& lines)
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

stepanov::Line readLine(std::istream& in)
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
