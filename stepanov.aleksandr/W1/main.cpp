#include <iostream>

namespace stepanov {
  struct Line {
    int* data;
    size_t size;
  };

  Line* readInputs(std::istream& in, size_t& lines);
  Line readLine(std::istream& in);
}

int main(int argc, char* argv[])
{
  size_t lines = 0;
  try {
    stepanov::Line* inputs = stepanov::readInputs(std::cin, lines);

    for (size_t i = 0; i < argc; i++) {
      delete[] inputs[i].data;
    }
    delete[] inputs;
  } catch (const std::bad_alloc& e) {
    std::cerr << e.what() << std::endl;
    return 1;
  }
  return 0;
}

stepanov::Line* readInputs(std::istream& in, size_t& lines)
{
  const size_t step = 10;
  size_t capacity = 10;
  stepanov::Line* mem = new stepanov::Line[capacity];

  stepanov::Line line = stepanov::readLine(in);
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
    lines++;
    line = stepanov::readLine(in);
  }
  return mem;
}

stepanov::Line readLine(std::istream& in)
{
  size_t size = 0;
  in >> size;
  stepanov::Line line = stepanov::Line {new int[size], size};

  for (size_t i = 0; i < size; i++) {
    in >> line.data[i];
    if (in.eof()) {
      throw std::logic_error("unexpected end of input");
    }
    if (in.bad()) {
      throw std::logic_error("bad input");
    }
  }
  return line;
}
