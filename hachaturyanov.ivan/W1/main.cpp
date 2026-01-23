#include <cstring>

int main(int argc, char** argv)
{
  const char* chars[] = {"size", "median", "maxln", "maxseq", "minln", "minseq", "negative", "positive", "medianln",
   "empty", "sum-negative", "sum-positive", "average", "sigma", "dobsov", "all"};

  if (argc != 1) {
    std::cerr << "Incorrect arg number\n";
    return 4;
  }
  for (size_t i = 0; i < sizeof(list); i++) {
    if (std::strcmp(argv[0], chars[i])) {
      std::cerr << "Incorrect characteristic's name\n";
      return 5;
    }
  }
  if (std::strcmp(argv[0], "size")) {
    std::cout << "<NOT SUPPORT>\n";
    return 0;
  }

  

}
