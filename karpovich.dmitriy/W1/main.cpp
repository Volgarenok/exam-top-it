#include <iostream>
#include <fstream>
namespace karpovich
{
  int readInt(std::ifstream &input, int &value);
}

int main(int argc, char **argv)
{
  if (argc != 2) {
    return 4;
  }
}

int karpovich::readInt(std::ifstream &input, int &value)
{
  if (input.eof()) {
    return 0;
  }
  char c = '/0';
  char str[32] = {};
  int pos = 0;
  int sign = 1;

  while (input.get(c) && std::isspace(c)) {
    if (c == '-') {
      sign = -1;
    } else if (c == '+') {
      sign = 1;
    } else if (std::isdigit(c)) {
      str[pos++] = c;
    } else {
      return 1;
    }
    if (pos == 0) {
      return 0;
    }
  }
  if (pos == 0) {
    while (input.get(c)) {
      if (std::isdigit(c)) {
        if (pos >= 31) {
          return 1;
        }
        str[pos++] = c;
      } else {
        return 1;
      }
    }
    if (pos == 0) {
      return 0;
    }
  } else {
    while (input.get(c)) {
      if (std::isdigit(c)) {
        if (pos >= 31) {
          return 0;
        }
        str[pos++] = c;
      } else {
        return 1;
      }
    }
  }
  str[pos] = '\0';

  char *end = nullptr;
  size_t val = std::strtol(str, &end, 10);
  if (*end != '\0') {
    return 1;
  }
  val *= sign;
  value = val;
  return 0;
}

