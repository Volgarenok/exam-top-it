#include <iostream>

namespace muhamadiarov
{
  void deleteMassive(int** massivePtr, size_t size)
  {
    for (size_t i = 0; i < size; ++i)
    {
      delete [] massivePtr[i];
    }
    delete [] massivePtr;
  }
  int* getMassiveNumbers(std::istream& in, size_t size)
  {
    int* massiveNumbers = new int [size];
    char ch = ' ';
    size_t i = 0;
    while (in >> ch && size != i)
    {
      if (ch == ' ')
      {
        delete [] massiveNumbers;
        throw std::logic_error("wrong size");	
      }
      massiveNumbers[i++] = ch; 
    }
    if (ch != ' ')
    {
      delete [] massiveNumbers;
      throw std::logic_error("wrong size");
    }
    return massiveNumbers;
  }
  int** getOutMassive(std::istream& in, size_t size)
  {
    bool is_skipws = in.flags() & std::ios_base::skipws;
    if (is_skipws)
    {
      in >> std::noskipws;
    }
    const size_t beginSize = 20;
    int **massivePtr = new int* [beginSize];
    size_t comp = beginSize;
    char ch = ' ';
    while (in >> ch && !in.eof())
    {
      try
      {
        if (size == comp)
	{
	  int** timeMassivePtr = new int* [comp + 20];
	  comp += 20;
          for (size_t i = 0; i < size; ++i)
	  {
	    timeMassivePtr[i] = massivePtr[i];
	  }
	  delete [] massivePtr;
	  massivePtr = timeMassivePtr;
	}
      }
      catch (const std::bad_alloc&)
      {
	deleteMassive(massivePtr, size);
	if (is_skipws)
	{
	  in >> std::skipws;
	}
	throw;
      }
      size_t sizeMassiveNumbers = ch;
      int* massiveNumbers = nullptr;
      if (sizeMassiveNumbers > 0)
      {
        try
	{
	  massiveNumbers = getMassiveNumbers(in, sizeMassiveNumbers);
	}
	catch (const std::bad_alloc&)
	{
	  deleteMassive(massivePtr, size);
	  if (is_skipws)
	  {
	    in >> std::skipws;
	  }
	  throw;
	}
      }
      massivePtr[size++] = massiveNumbers;
    }
    if (in.fail())
    {
      throw std::ios_base::failure; 
    }
    if (is_skipws)
    {
      in >> std::skipws;
    }
    return massivePtr;
  }
}

int main(int argc, char* argv[])
{
  namespace muh = muhamadiarov;
  int** massivePtr = nullptr;
  size_t size = 0; 
  try
  {
    massivePtr = getOutMassive(std::cin, size);
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Wrong creating dynamic members\n";
    return 1;
  }
  catch (const std::ios_base::failure)
  {
    std::cerr << "Wrong input\n";
    return 6;
  }
  catch (const std::logic_error&)
  {
    std::cerr << "Wrong size\n";
    return 2;
  }
  if (massivePtr == nullptr)
  {
    std::cerr << "There are not elements\n";
    return 3;
  }
}
