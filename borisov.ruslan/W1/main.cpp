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

const char* validateArguments(int argc, char* argv[])
{
  if (argc != 2)
  {
    printError("Invalid number of arguments. Usage: ./lab trait", INVALID_ARGS);
  }
  return argv[1];
}
}

int main(int argc, char* argv[])
{
  using namespace borisov;
  
  const char* trait = validateArguments(argc, argv);
  
  if (std::strcmp(trait, "size") != 0 &&
      std::strcmp(trait, "negative") != 0 &&
      std::strcmp(trait, "positive") != 0)
  {
    std::cout << "<NOT SUPPORT>" << std::endl;
    printError("Unknown trait", UNKNOWN_TRAIT);
  }
  
  return SUCCESS;
}