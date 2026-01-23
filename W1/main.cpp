#include <iostream>

int main()
{
  int res_size = 1;
  int *res = new int[res_size];
  while (!std::cin.eof())
  {
    int n = 0;
    std::cin>>n;
    int *temp_m = new int[n];
    for (size_t i = 0; i<n; i++)
    {
      std::cin>>temp_m[i];
    }
    add(res, temp_m, res_size, n);
  }
  
  return 0;
}

int add(int* a,int* b, int na, int nb)
{
  return 0;
}
