#include <iostream>

int main(int argc, char** argv)
{
  bool f = 0;
  while(1)
  {
    size_t n = 0;
    if (!std::cin >> n)
    {
      if (std::cin.eof())
      {
        if (f)
        {
          break;
        }
        else
        {
          return 6;
        }
      }
      else
      {
        return 2;
      }
    }
    f = 1;
    int* mas = nullptr;
    try
    {
      int* mas = new int[n];
    }
    catch (...)
    {
      return 1;
    }
    for (int i = 0; i < n; ++i)
    {
      if (!std::cin >> mas[i])
      {
        if (std::cin.eof())
        {
          if (i == 0)
          {
            return 3;
          }
          else
          {
            return 7;
          }
        }
        return 2;
      }
      
    }

  } 
}
