#include <sequence_io.hpp>

#include <fstream>
#include <iostream>
#include <string>

namespace alekseev
{

constexpr int kExitOk = 0;
constexpr int kExitNoMemory = 1;
constexpr int kExitParseError = 2;
constexpr int kExitNoElements = 3;
constexpr int kExitBadArgs = 4;
constexpr int kExitUnknownTrait = 5;
constexpr int kExitEmptyInput = 6;
constexpr int kExitFileOpenFailed = 11;
constexpr int kExitFileEmpty = 12;
constexpr int kExitFilePrematureEof = 13;

}

int main(int argc, char* argv[])
{
  try
  {
    if (argc < 4)
    {
      std::cerr << "Usage: ./lab trait output input1 [input2 ...]" << std::endl;
      return alekseev::kExitBadArgs;
    }

    const char* trait_str = argv[1];
    const std::string output_path = argv[2];

    if (!alekseev::isKnownTrait(trait_str))
    {
      std::cerr << "Unknown trait" << std::endl;
      return alekseev::kExitUnknownTrait;
    }

    const alekseev::Trait trait = alekseev::parseTrait(trait_str);

    std::ofstream output(output_path.c_str(), std::ios::out | std::ios::trunc);
    if (!output)
    {
      std::cerr << "Failed to open output file" << std::endl;
      return alekseev::kExitFileOpenFailed;
    }

    for (int arg_index = 3; arg_index < argc; ++arg_index)
    {
      const std::string input_path = argv[arg_index];
      std::ifstream input(input_path.c_str());

      if (!input)
      {
        std::cerr << "Failed to open input file" << std::endl;
        return alekseev::kExitFileOpenFailed;
      }

      bool file_saw_any_token = false;

      while (true)
      {
        alekseev::Sequence sequence;
        const alekseev::ReadStatus status =
            alekseev::readSequenceWithSize(input, sequence, file_saw_any_token);

        if (status == alekseev::ReadStatus::kEofBeforeSequence)
        {
          break;
        }

        if (status == alekseev::ReadStatus::kParseError)
        {
          std::cerr << "Failed to parse input number" << std::endl;
          return alekseev::kExitParseError;
        }

        if (status == alekseev::ReadStatus::kPrematureEof)
        {
          std::cerr << "Unexpected EOF while reading sequence" << std::endl;
          return alekseev::kExitFilePrematureEof;
        }

        output << alekseev::formatSequenceLine(sequence) << '\n';
      }
    }

    if (trait == alekseev::Trait::kNotSupported)
    {
      std::cout << "<NOT SUPPORT>" << std::endl;
      return alekseev::kExitOk;
    }

    std::cout << 0 << std::endl;
    return alekseev::kExitOk;
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Failed to allocate memory" << std::endl;
    return alekseev::kExitNoMemory;
  }
  catch (const std::exception& ex)
  {
    std::cerr << "Internal error: " << ex.what() << std::endl;
    return alekseev::kExitParseError;
  }
  catch (...)
  {
    std::cerr << "Internal error" << std::endl;
    return alekseev::kExitParseError;
  }
}
