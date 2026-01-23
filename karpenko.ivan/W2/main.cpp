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

  struct SequencesData
  {
    Sequence* sequences;
    long long count;
    long long totalElements;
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
    const int supportedTraitsCount = 3;
    
    for (int i = 0; i < supportedTraitsCount; ++i)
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
    if (fileData.files != nullptr)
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
    }
    fileData.count = 0;
  }

  SequencesData readSequencesFromFiles(FileData& fileData)
  {
    SequencesData sequencesData;
    sequencesData.sequences = nullptr;
    sequencesData.count = 0;
    sequencesData.totalElements = 0;
    
    bool hasAnyElements = false;
    bool emptyFileFound = false;
    bool incompleteSequenceFound = false;

    try
    {
      sequencesData.sequences = new Sequence[fileData.count];
    }
    catch (const std::bad_alloc&)
    {
      printErrorAndExit("Memory allocation failed", 1);
    }

    for (int fileIndex = 0; fileIndex < fileData.count; ++fileIndex)
    {
      long long sequenceSize = 0;
      if (!(fileData.files[fileIndex] >> sequenceSize))
      {
        if (fileData.files[fileIndex].eof())
        {
          emptyFileFound = true;
          continue;
        }
        else
        {
          printErrorAndExit("Failed to read sequence size", 2);
        }
      }

      if (sequenceSize < 0)
      {
        printErrorAndExit("Invalid sequence size", 2);
      }

      Sequence newSequence;
      newSequence.size = sequenceSize;
      newSequence.elements = nullptr;

      if (sequenceSize > 0)
      {
        hasAnyElements = true;
        try
        {
          newSequence.elements = new long long[sequenceSize];
        }
        catch (const std::bad_alloc&)
        {
          printErrorAndExit("Memory allocation failed", 1);
        }

        for (long long i = 0; i < sequenceSize; ++i)
        {
          if (!(fileData.files[fileIndex] >> newSequence.elements[i]))
          {
            delete[] newSequence.elements;
            incompleteSequenceFound = true;
            break;
          }
        }
        
        if (incompleteSequenceFound)
        {
          break;
        }
      }

      sequencesData.sequences[sequencesData.count] = newSequence;
      sequencesData.totalElements += sequenceSize;
      sequencesData.count++;
    }

    if (emptyFileFound)
    {
      printErrorAndExit("Empty file found", 12);
    }

    if (incompleteSequenceFound)
    {
      printErrorAndExit("Incomplete sequence in file", 13);
    }

    if (!hasAnyElements && sequencesData.count > 0)
    {
      printErrorAndExit("All sequences are empty", 3);
    }

    return sequencesData;
  }

  void writeSequencesToFile(const char* outputFilename, const SequencesData& sequencesData)
  {
    std::ofstream outputFile(outputFilename);
    if (!outputFile.is_open())
    {
      printErrorAndExit("Cannot open output file", 11);
    }

    for (long long i = 0; i < sequencesData.count; ++i)
    {
      const Sequence& seq = sequencesData.sequences[i];
      for (long long j = 0; j < seq.size; ++j)
      {
        outputFile << seq.elements[j];
        if (j < seq.size - 1)
        {
          outputFile << " ";
        }
      }
      if (i < sequencesData.count - 1)
      {
        outputFile << "\n";
      }
    }

    outputFile.close();
  }

  void calculateAndPrintTrait(const char* trait, const SequencesData& sequencesData)
  {
    if (stringsEqual(trait, "size"))
    {
      std::cout << sequencesData.totalElements << std::endl;
    }
    else if (stringsEqual(trait, "negative"))
    {
      long long negativeCount = 0;
      for (long long i = 0; i < sequencesData.count; ++i)
      {
        const Sequence& seq = sequencesData.sequences[i];
        for (long long j = 0; j < seq.size; ++j)
        {
          if (seq.elements[j] < 0)
          {
            if (negativeCount == LLONG_MAX)
            {
              std::cout << LLONG_MAX << std::endl;
              return;
            }
            ++negativeCount;
          }
        }
      }
      std::cout << negativeCount << std::endl;
    }
    else if (stringsEqual(trait, "positive"))
    {
      long long positiveCount = 0;
      for (long long i = 0; i < sequencesData.count; ++i)
      {
        const Sequence& seq = sequencesData.sequences[i];
        for (long long j = 0; j < seq.size; ++j)
        {
          if (seq.elements[j] > 0)
          {
            if (positiveCount == LLONG_MAX)
            {
              std::cout << LLONG_MAX << std::endl;
              return;
            }
            ++positiveCount;
          }
        }
      }
      std::cout << positiveCount << std::endl;
    }
  }

  void freeSequences(SequencesData& sequencesData)
  {
    if (sequencesData.sequences != nullptr)
    {
      for (long long i = 0; i < sequencesData.count; ++i)
      {
        if (sequencesData.sequences[i].elements != nullptr)
        {
          delete[] sequencesData.sequences[i].elements;
          sequencesData.sequences[i].elements = nullptr;
        }
      }
      delete[] sequencesData.sequences;
      sequencesData.sequences = nullptr;
    }
    sequencesData.count = 0;
    sequencesData.totalElements = 0;
  }
}

int main(int argc, char* argv[])
{
  karpenko::FileData inputFiles = {nullptr, 0};
  karpenko::SequencesData sequencesData = {nullptr, 0, 0};
  
  try
  {
    karpenko::validateCommandLineArguments(argc, argv);
    inputFiles = karpenko::openInputFiles(argc, argv);
    sequencesData = karpenko::readSequencesFromFiles(inputFiles);
    karpenko::writeSequencesToFile(argv[2], sequencesData);
    karpenko::calculateAndPrintTrait(argv[1], sequencesData);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Unexpected error: " << e.what() << std::endl;
    karpenko::freeSequences(sequencesData);
    karpenko::closeInputFiles(inputFiles);
    return 2;
  }
  catch (...)
  {
    std::cerr << "Unknown error occurred" << std::endl;
    karpenko::freeSequences(sequencesData);
    karpenko::closeInputFiles(inputFiles);
    return 2;
  }

  karpenko::freeSequences(sequencesData);
  karpenko::closeInputFiles(inputFiles);

  return 0;
}
