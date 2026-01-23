#include <iostream>
#include <vector>
#include <forward_list>
#include <cstring>
int main(int argc, char **argv)
{
  if (argc != 2) {
    std::cerr << "Usage: " << argv[0] << " trait\n";
    return 4;
  }

  std::string trait = argv[1];
  const char *traits[] = {"lengths", "average", "minimums", "maximums", "sums"};
  bool valid = false;
  for (const char *t : traits) {
    if (strcmp(trait.c_str(), t) == 0) {
      valid = true;
      break;
    }
  }
  if (!valid) {
    std::cerr << "Invalid trait" << std::endl;
    return 5;
  }
}
