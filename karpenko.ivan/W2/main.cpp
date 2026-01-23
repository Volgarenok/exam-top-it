#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cstring>
#include <climits>

namespace karpenko
{
  const int MAX_TRAIT_LENGTH = 20;

  struct Sequence
  {
    long long* elements;
    long long size;
  };

  struct FileData
  {
    std::ifstream* files;
    int count;
  };

  void printErrorAndExit(const char* message, int exitCode)
  {
    std::cerr << message << std::endl;
    std::exit(exitCode);
  }

  bool stringsEqual(const char* first, const char* second)
  {
    int index = 0;
    while (first[index] != '\0' && second[index] != '\0' && first[index] == second[index])
    {
      ++index;
    }
    return first[index] == second[index];
  }

  bool isSupportedTrait(const char* trait)
  {
    const char* supportedTraits[] = {"size", "negative", "positive"};
    for (int i = 0; i < 3; ++i)
    {
      if (stringsEqual(trait, supportedTraits[i]))
      {
        return true;
      }
    }
    return false;
  }

  void validateCommandLineArguments(int argc, char* argv[])
  {
    if (argc < 4)
    {
      printErrorAndExit("Usage: ./lab trait output input1 input2 ...", 1);
    }

    const char* trait = argv[1];
    int traitLength = 0;
    while (trait[traitLength] != '\0' && traitLength < MAX_TRAIT_LENGTH)
    {
      ++traitLength;
    }

    if (traitLength >= MAX_TRAIT_LENGTH)
    {
      std::cerr << "Trait name too long" << std::endl;
      std::exit(5);
    }

    if (!isSupportedTrait(trait))
    {
      std::cerr << "Trait not supported" << std::endl;
      std::exit(5);
    }
  }

  FileData openInputFiles(int argc, char* argv[])
  {
    FileData fileData;
    fileData.count = argc - 3;
    
    try
    {
      fileData.files = new std::ifstream[fileData.count];
    }
    catch (const std::bad_alloc&)
    {
      printErrorAndExit("Memory allocation failed", 1);
    }

    bool allFilesOpened = true;
    for (int i = 0; i < fileData.count; ++i)
    {
      fileData.files[i].open(argv[i + 3]);
      if (!fileData.files[i].is_open())
      {
        std::cerr << "Cannot open file: " << argv[i + 3] << std::endl;
        allFilesOpened = false;
      }
    }

    if (!allFilesOpened)
    {
      delete[] fileData.files;
      printErrorAndExit("File opening error", 11);
    }

    return fileData;
  }

  void closeInputFiles(FileData& fileData)
  {
    for (int i = 0; i < fileData.count; ++i)
    {
      if (fileData.files[i].is_open())
      {
        fileData.files[i].close();
      }
    }
    delete[] fileData.files;
    fileData.files = nullptr;
    fileData.count = 0;
  }
}

int main(int argc, char* argv[])
{
  karpenko::validateCommandLineArguments(argc, argv);
  
  karpenko::FileData inputFiles = karpenko::openInputFiles(argc, argv);
  
  std::cout << "Successfully opened " << inputFiles.count << " input files" << std::endl;
  
  karpenko::closeInputFiles(inputFiles);

  return 0;
}
