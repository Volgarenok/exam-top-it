#include <iostream>

int main()
{
  int *res = new int[1];
  while (!std::cin.eof())
  {
    int n = 0;
    std::cin>>n;
    int *temp_m = new int[n];
    for (size_t i = 0; i<n; i++)
    {
      std::cin>>temp_m[i];
    }
    add(res,temp_m)
  }
  return 0;
}

int add(int* a,int* b)
{
  return 0;
}
