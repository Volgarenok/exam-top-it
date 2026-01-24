#include <iostream>
#include <fstream>
#include <string>

namespace loseva
{
  struct Sequence
  {
    int* data = nullptr;
    size_t size = 0;

    void clear()
    {
      delete[] data;
      data = nullptr;
    }
  };

  struct Collection
  {
    Sequence* items = nullptr;
    size_t count = 0;
    long long totalElements = 0;

    ~Collection()
    {
      if (items)
      {
        for (size_t i = 0; i < count; ++i)
        {
          items[i].clear();
        }
        delete[] items;
      }
    }

    int add(int* d, size_t s)
    {
      Sequence* next = new(std::nothrow) Sequence[count + 1];
      if (!next)
      {
        delete[] d;
        return 1;
      }
      for (size_t i = 0; i < count; ++i)
      {
        next[i] = items[i];
      }
      delete[] items;
      items = next;
      items[count].data = d;
      items[count].size = s;
      count++;
      totalElements += s;
      return 0;
    }
  };

  int readFile(const std::string& filename, Collection& col)
  {
    std::ifstream file(filename);
    if (!file.is_open())
    {
      return 11;
    }
    // Проверка на пустой файл
    file >> std::ws;
    if (file.peek() == std::ifstream::traits_type::eof())
    {
      return 12;
    }

    int nInt = 0;
    while (file >> nInt)
    {
      if (nInt < 0)
      {
        return 2;
      }
      size_t n = static_cast<size_t>(nInt);
      int* buf = nullptr;
      if (n > 0)
      {
        buf = new(std::nothrow) int[n];
        if (!buf)
        {
          return 1;
        }
      }
      for (size_t i = 0; i < n; ++i)
      {
        if (!(file >> buf[i]))
        {
          delete[] buf;
          return 13;
        }
      }
      if (col.add(buf, n) != 0)
      {
        return 1;
      }
    }
    return 0;
  }

  int writeOutput(const std::string& filename, const Collection& col)
  {
    std::ofstream out(filename);
    if (!out.is_open())
    {
      return 11;
    }
    for (size_t i = 0; i < col.count; ++i)
    {
      for (size_t j = 0; j < col.items[i].size; ++j)
      {
        out << col.items[i].data[j];
        if (j + 1 < col.items[i].size)
        {
          out << " ";
        }
      }
      out << "\n";
    }
    return 0;
  }

  void calculate(const Collection& col, const std::string& trait)
  {
    if (trait == "size")
    {
      std::cout << col.totalElements << std::endl;
    }
    else if (trait == "maxln")
    {
      size_t res = 0;
      if (col.count > 0)
      {
        res = col.items[0].size;
        for (size_t i = 1; i < col.count; ++i)
        {
          if (col.items[i].size > res)
          {
            res = col.items[i].size;
          }
        }
      }
      std::cout << res << std::endl;
    }
    else if (trait == "minln")
    {
      size_t res = 0;
      if (col.count > 0)
      {
        res = col.items[0].size;
        for (size_t i = 1; i < col.count; ++i)
        {
          if (col.items[i].size < res)
          {
            res = col.items[i].size;
          }
        }
      }
      std::cout << res << std::endl;
    }
    else
    {
      std::cout << "<NOT SUPPORT>" << std::endl;
    }
  }
}

int main(int argc, char* argv[])
{
  if (argc < 4)
  {
    return 4;
  }

  loseva::Collection col;
  std::string trait = argv[1];
  std::string outputName = argv[2];

  for (int i = 3; i < argc; ++i)
  {
    int status = loseva::readFile(argv[i], col);
    if (status != 0)
    {
      return status;
    }
  }

  // П. 3: Если во всех файлах только пустые последовательности
  if (col.count > 0 && col.totalElements == 0)
  {
    loseva::writeOutput(outputName, col);
    return 3;
  }

  // Запись выходного файла обязательна (п. 4)
  int writeStatus = loseva::writeOutput(outputName, col);
  if (writeStatus != 0)
  {
    return writeStatus;
  }

  loseva::calculate(col, trait);

  return 0;
}
