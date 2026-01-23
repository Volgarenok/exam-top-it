#include <cstdlib>
#include <cstring>
#include <iostream>

int main(int argc, char *argv[])
{
  if (argc != 2) {
    std::cerr << "Invalid number of arguments" << std::endl;
    return 4;
  }

  char *trait = argv[1];

  if (strcmp(trait, "size") == 0) {
  } else {
    std::cout << "<NOT SUPPORT>" << std::endl;
    return 0;
  }

  int value;
  bool inputEmpty = true;
  bool hasAnyElements = false;
  bool expectingSize = true;
  int expectedElements = 0;
  int elementsReadInCurrent = 0;
  int totalElements = 0;
  
  while (std::cin >> value) {
    inputEmpty = false;
    
    if (expectingSize) {
      if (value < 0) {
        std::cerr << "Invalid sequence size" << std::endl;
        return 2;
      }
      expectedElements = value;
      elementsReadInCurrent = 0;
      expectingSize = false;
      if (expectedElements == 0) {
        expectingSize = true;
      }
    } else {
      elementsReadInCurrent++;
      totalElements++;
      hasAnyElements = true;
      if (elementsReadInCurrent >= expectedElements) {
        expectingSize = true;
      }
    }
  }

  if (std::cin.fail() && !std::cin.eof()) {
    std::cerr << "Failed to read number" << std::endl;
    return 2;
  }

  if (inputEmpty) {
    std::cerr << "Empty input" << std::endl;
    return 6;
  }

  if (!expectingSize && elementsReadInCurrent < expectedElements) {
    std::cerr << "Incomplete sequence" << std::endl;
    return 7;
  }

  if (!hasAnyElements && totalElements == 0) {
    std::cerr << "No elements" << std::endl;
    return 3;
  }

  if (strcmp(trait, "size") == 0) {
    std::cout << totalElements << std::endl;
  }

  return 0;
}