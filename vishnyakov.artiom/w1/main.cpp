#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>

class Sequence
{
private:
  std::vector<int> elements;

public:
  Sequence() = default;

  void addElement(int value)
  {
    elements.push_back(value);
  }

  size_t size() const
  {
    return elements.size();
  }

  bool empty() const
  {
    return elements.empty();
  }

  int operator[](size_t index) const
  {
    return elements[index];
  }

  const std::vector<int>& getElements() const
  {
    return elements;
  }
};

class SequenceProcessor
{
private:
  std::vector<Sequence> sequences;
  std::vector<int> allElements;
  bool hasInput = false;

  void collectAllElements()
  {
    allElements.clear();
    for (const auto& seq : sequences)
    {
      for (int elem : seq.getElements())
      {
        allElements.push_back(elem);
      }
    }
    std::sort(allElements.begin(), allElements.end());
  }

public:
  SequenceProcessor() = default;

  int processInput()
  {
    int size = 0;
    while (std::cin >> size)
    {
      hasInput = true;

      if (size < 0)
      {
        std::cerr << "Negative sequence size" << '\n';
        return 2;
      }

      Sequence seq;

      for (int i = 0; i < size; ++i)
      {
        int elem = 0;
        if (!(std::cin >> elem))
        {
          std::cerr << "Failed to read sequence element" << '\n';
          return 7;
        }
        seq.addElement(elem);
      }

      sequences.push_back(seq);
    }

    if (!hasInput)
    {
      std::cerr << "Empty input" << '\n';
      return 6;
    }

    if (std::cin.bad())
    {
      std::cerr << "Input error" << '\n';
      return 2;
    }

    bool hasElements = false;
    for (const auto& seq : sequences)
    {
      if (!seq.empty())
      {
        hasElements = true;
        break;
      }
    }

    if (!hasElements)
    {
      std::cerr << "No elements found" << '\n';
      return 3;
    }

    collectAllElements();
    return 0;
  }

  void printSize() const
  {
    size_t total = 0;
    for (const auto& seq : sequences)
    {
      total += seq.size();
    }
    std::cout << total << '\n';
  }

  void printMedian()
  {
    if (allElements.empty())
    {
      collectAllElements();
    }

    if (allElements.empty())
    {
      std::cout << "0" << '\n';
      return;
    }

    size_t n = allElements.size();
    if (n % 2 == 0)
    {
      double median = (allElements[n / 2 - 1] + allElements[n / 2]) / 2.0;
      std::cout << median << '\n';
    }
    else
    {
      std::cout << allElements[n / 2] << '\n';
    }
  }
  void printMaxLength() const
  {
    size_t maxLen = 0;
    for (const auto& seq : sequences)
    {
      if (seq.size() > maxLen)
      {
        maxLen = seq.size();
      }
    }
    std::cout << maxLen << std::endl;
  }
};

int main(int argc, char *argv[])
{
  if (argc != 2)
  {
    std::cerr << "Incorrect command line arguments" << '\n';
    return 4;
  }

  std::string trait = argv[1];

  try
  {
    SequenceProcessor processor;

    int result = processor.processInput();

    if (trait == "size")
    {
      processor.printSize();
    }
    else if (trait == "median")
    {
      processor.printMedian();
    }
    else if (trait == "maxln")
    {
      processor.printMaxLength();
    }
    else
    {
      std::cout << "<NOT SUPPORT>" << '\n';
      return 5;
    }

  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Memory allocation failed" << '\n';
    return 1;
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << '\n';
    return 2;
  }
  catch (...)
  {
    std::cerr << "Unknown error" << '\n';
    return 2;
  }

  return 0;
}