#include <iostream>
#include <cstdlib>
#include <cstring>

namespace borisov
{

enum ErrorCode
{
  SUCCESS = 0,
  MEMORY_ERROR = 1,
  PARSE_ERROR = 2,
  NO_ELEMENTS = 3,
  INVALID_ARGS = 4,
  UNKNOWN_TRAIT = 5,
  EMPTY_INPUT = 6,
  INSUFFICIENT_DATA = 7
};

struct Sequence
{
  int* data;
  int size;
};

void printError(const char* message, ErrorCode code)
{
  std::cerr << "Error: " << message << std::endl;
  std::exit(code);
}
}

int main()
{

}