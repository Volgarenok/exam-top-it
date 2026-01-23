#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits>

int main(int argc, char *argv[])
{
  if (argc != 2) {
    std::cerr << "Invalid number of arguments" << std::endl;
    return 4;
  }

  char *trait = argv[1];

  bool sizeSupported = false;
  bool maxlnSupported = false;
  bool minlnSupported = false;

  if (strcmp(trait, "size") == 0) {
    sizeSupported = true;
  } else if (strcmp(trait, "maxln") == 0) {
    maxlnSupported = true;
  } else if (strcmp(trait, "minln") == 0) {
    minlnSupported = true;
  } else if (strcmp(trait, "all") == 0) {
    sizeSupported = true;
    maxlnSupported = true;
    minlnSupported = true;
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
  int maxSequenceSize = 0;
  int minSequenceSize = std::numeric_limits<int>::max();
  int currentSequenceSize = 0;
  
  while (std::cin >> value) {
    inputEmpty = false;
    
    if (expectingSize) {
      if (value < 0) {
        std::cerr << "Invalid sequence size" << std::endl;
        return 2;
      }
      expectedElements = value;
      elementsReadInCurrent = 0;
      currentSequenceSize = 0;
      expectingSize = false;
      if (expectedElements == 0) {
        expectingSize = true;
      }
    } else {
      elementsReadInCurrent++;
      totalElements++;
      currentSequenceSize++;
      hasAnyElements = true;
      if (elementsReadInCurrent >= expectedElements) {
        if (currentSequenceSize > maxSequenceSize) {
          maxSequenceSize = currentSequenceSize;
        }
        if (currentSequenceSize < minSequenceSize) {
          minSequenceSize = currentSequenceSize;
        }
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

  if (strcmp(trait, "size") == 0 && sizeSupported) {
    std::cout << totalElements << std::endl;
  } else if (strcmp(trait, "maxln") == 0 && maxlnSupported) {
    std::cout << maxSequenceSize << std::endl;
  } else if (strcmp(trait, "minln") == 0 && minlnSupported) {
    if (minSequenceSize == std::numeric_limits<int>::max()) {
      std::cout << 0 << std::endl;
    } else {
      std::cout << minSequenceSize << std::endl;
    }
  } else if (strcmp(trait, "all") == 0) {
    std::cout << totalElements << std::endl;
    std::cout << maxSequenceSize << std::endl;
    if (minSequenceSize == std::numeric_limits<int>::max()) {
      std::cout << 0 << std::endl;
    } else {
      std::cout << minSequenceSize << std::endl;
    }
  }

  return 0;
}