#include <iostream>
#include <fstream>
#include "../common/allMethods.hpp"

int main(int argc, char* args[])
{
  if (argc < 4) {
    return 4;
  }

  const char* trait = args[1];
  const char* outputFilename = args[2];

  size_t countCommands = 16;
  const char* parametrs[] = {
    "size", "median", "maxln", "maxseq", "minln", "minseq", "negative", "positive", "medianln",
    "empty", "sum-negative", "sum-positive", "average", "sigma", "dobsov", "all"
  };

  int matched = kuznetsov::match(parametrs, trait, countCommands);

  std::ofstream outputFile(outputFilename);
  if (!outputFile.is_open()) {
    return 11;
  }

  if (matched == -1) {
    outputFile.close();
    return 5;
  }


}



