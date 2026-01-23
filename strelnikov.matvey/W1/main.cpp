#include <iostream>

bool check_trait(char *trait);

void input_array(int *arr)
{}

int main(int argc, char **argv)
{
  if (argc != 2) {
    return 4;
  }
  if (!check_trait(argv[2])) {
    std::cout << "Not support\n";
  }
  int *array = nullptr;
  input_array(array);
}
