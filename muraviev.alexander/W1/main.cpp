#include <iostream>
#include <cstring>

int main(int argc, char* argv[]) {
  if (argc != 2) {
    std::cerr << "Invalid arguments\n";
    return 4;
  }

  const char* arg = argv[1];

  bool support = (
    strcmp(arg, "size") == 0 || 
    strcmp(arg, "negative") == 0 || 
    strcmp(arg, "positive") == 0
    );

  if (!support) {
    std::cout << "<NOT SUPPORT>";
    return 5;
  }
  return 0;
}
