#include <iostream>
#include <string>
#include <fstream>
int main(int argc, char *argv[])
{
  if (argc < 4) {
    return 1;
  }
  std::string trait = argv[1];
  std::string outputName = argv[2];

  std::ofstream outFile(outputName);
  if (!outFile.is_open()) {
    return 11;
  }
  return 0;
}
