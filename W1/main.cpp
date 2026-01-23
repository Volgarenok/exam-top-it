#include <iostream>
#include <string>

int main(string trait)
{
  int res_size = 0;
  int num = 0;
  int *res = new int[1];
  int *sizes = new int[1];
  while (!std::cin.eof())
  {
    size_t n = 0;
    std::cin>>n;
    int *temp_m = new int[n];
    for (size_t i = 0; i<n; i++)
    {
      std::cin>>temp_m[i];
    }
    add(res, temp_m, res_size, n);
    delete [] temp_m;
    append(sizes,n,num);
  }
  if (trait == "size")
  {
    std::cout<<res_size;
  }
  if (trait=="maxln")
  {
    std::cout<<get_maxln(sizes, num);
  }
  return 0;
}

void append(int* a, int b, size_t& size)
{
  int* newres = new int[size+1];
  for (size_t i=0; i<size;i++)
  {
    newres[i] = a[i];
  }
  newres[size] = b;
  delete[] a;
  *a = *newres;
  *newres = nullptr;
  size++;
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

int get_maxln(int *a, size_t size)
{
  int mx = 0;
  for (size_t i = 0; i<size; i++)
  {
    if (a[i]>mx)
    {
      mx = a[i];
    }
  }
  return mx;
}
