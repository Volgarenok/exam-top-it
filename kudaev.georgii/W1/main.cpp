#include <iostream>

int main(int argc, char** argv)
{
  bool any_sequence_read = false;
  if (argc != 2)
  {
    std::cerr << "Invalid number of arguments\n";
    return 4;
  }
  const char* trait = argv[1];
  bool is_size = false;
  bool is_median = false;
  if (trait[0] == 's' && trait[1] == 'i' && trait[2] == 'z' && trait[3] == 'e' && trait[4] == '\0')
  {
    is_size = true;
  }
  if (trait[0] == 'm' && trait[1] == 'e' && trait[2] == 'd' && trait[3] == 'i' && trait[4] == 'a' && trait[5] == 'n' && trait[6] == '\0')
  {
    is_median = true;
  }
  if (!is_size && !is_median)
  {
    std::cout << "<NOT SUPPORT>\n";
    return 5;
  }
}
