#include <iostream>
#include <string>

int main(string trait)
{
  int res_size = 0;
  int num = 0;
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
    add(res, temp_m, res_size, n);
    delete [] temp_m;
    num++;
  }
  if (trait == "size")
  {
    std::cout<<get_size(res_size,num);
  }
  return 0;
}

void add(int* a,int* b, int& na, int nb)
{
  int *newres = new int[na+nb];
  for (size_t i = 0; i<na+nb; i++)
  {
    if (i<na)
    {
      newres[i] = a[i];
    }
    else
    {
      newres[i] = b[i-na];
    }
  }
  delete[] a;
  *a = *newres;
  *newres = nullptr;
  na = na+nb;
}

int get_size(int s, int n)
{
  return s-n;
}
