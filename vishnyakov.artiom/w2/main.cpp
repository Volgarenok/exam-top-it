#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <fstream>
#include <sstream>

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

  std::string toString() const
  {
    std::ostringstream oss;
    if (!elements.empty())
    {
      oss << elements[0];
      for (size_t i = 1; i < elements.size(); ++i)
      {
        oss << " " << elements[i];
      }
    }
    return oss.str();
  }
};

class SequenceProcessor
{
private:
  std::vector<Sequence> sequences;
  std::vector<int> allElements;
  bool hasAnyElements = false;
  bool fileReadError = false;
  bool emptyFileFound = false;
  bool incompleteSequenceFound = false;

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

  int parseInputFile(std::ifstream& file)
  {
    int size = 0;
    bool fileHasContent = false;

    while (file >> size)
    {
      fileHasContent = true;

      if (size < 0)
      {
        return 2;
      }

      Sequence seq;

      for (int i = 0; i < size; ++i)
      {
        int elem = 0;
        if (!(file >> elem))
        {
          incompleteSequenceFound = true;
          return 7;
        }
        seq.addElement(elem);
      }

      sequences.push_back(seq);
      if (!seq.empty())
      {
        hasAnyElements = true;
      }
    }

    if (!fileHasContent)
    {
      emptyFileFound = true;
    }

    if (file.bad())
    {
      return 2;
    }

    return 0;
  }

public:
  SequenceProcessor() = default;

  int processInputFiles(const std::vector<std::string>& inputFiles)
  {
    for (const auto& filename : inputFiles)
    {
      std::ifstream file(filename);
      if (!file.is_open())
      {
        fileReadError = true;
        continue;
      }

      int result = parseInputFile(file);
      if (result != 0 && result != 7)
      {
        file.close();
        return result;
      }

      file.close();
    }

    if (fileReadError)
    {
      return 11;
    }

    if (emptyFileFound)
    {
      return 12;
    }

    if (incompleteSequenceFound)
    {
      return 13;
    }

    if (!hasAnyElements)
    {
      return 3;
    }

    collectAllElements();
    return 0;
  }

  int writeOutputFile(const std::string& outputFilename) const
  {
    std::ofstream outFile(outputFilename);
    if (!outFile.is_open())
    {
      return 11;
    }

    for (size_t i = 0; i < sequences.size(); ++i)
    {
      std::string line = sequences[i].toString();
      outFile << line;
      if (i != sequences.size() - 1)
      {
        outFile << std::endl;
      }
    }

    outFile.close();
    return 0;
  }

  void printSize() const
  {
    size_t total = 0;
    for (const auto& seq : sequences)
    {
      total += seq.size();
    }
    std::cout << total << std::endl;
  }

  void printMedian()
  {
    if (allElements.empty())
    {
      collectAllElements();
    }

    if (allElements.empty())
    {
      std::cout << "0" << std::endl;
      return;
    }

    size_t n = allElements.size();
    if (n % 2 == 0)
    {
      double median = (allElements[n / 2 - 1] + allElements[n / 2]) / 2.0;
      std::cout << std::fixed << std::setprecision(1) << median << std::endl;
    }
    else
    {
      std::cout << allElements[n / 2] << std::endl;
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
int main(int argc, char* argv[])
{
  if (argc < 4)
  {
    std::cerr << "Usage: " << argv[0] << " trait output input1 input2 ..." << std::endl;
    return 4;
  }

  std::string trait = argv[1];
  std::string outputFile = argv[2];

  std::vector<std::string> inputFiles;
  for (int i = 3; i < argc; ++i)
  {
    inputFiles.push_back(argv[i]);
  }

  SequenceProcessor processor;

  try
  {
    int processResult = processor.processInputFiles(inputFiles);
    if (processResult != 0)
    {
      int writeResult = processor.writeOutputFile(outputFile);
      if (writeResult != 0 && writeResult != 11)
      {
        std::cerr << "Failed to write output file" << std::endl;
        return writeResult;
      }

      if (processResult == 11)
      {
        std::cerr << "Failed to open input file" << std::endl;
      }
      else if (processResult == 12)
      {
        std::cerr << "Empty file found" << std::endl;
      }
      else if (processResult == 13)
      {
        std::cerr << "Incomplete sequence found" << std::endl;
      }
      else if (processResult == 3)
      {
        std::cerr << "No elements found in any file" << std::endl;
      }

      return processResult;
    }

    int writeResult = processor.writeOutputFile(outputFile);
    if (writeResult != 0)
    {
      std::cerr << "Failed to write output file" << std::endl;
      return writeResult;
    }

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
      std::cout << "<NOT SUPPORT>" << std::endl;
      return 5;
    }

  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Memory allocation failed" << std::endl;
    processor.writeOutputFile(outputFile);
    return 1;
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << std::endl;
    processor.writeOutputFile(outputFile);
    return 2;
  }
  catch (...)
  {
    std::cerr << "Unknown error" << std::endl;
    processor.writeOutputFile(outputFile);
    return 2;
  }

  return 0;
}

