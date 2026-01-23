#include <cerrno>
#include <climits>
#include <cstring>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace alekseev
{

enum class Trait
{
  kSize,
  kPositive,
  kNegative,
  kDobsov,
  kNotSupported
};

enum class ReadStatus
{
  kOk,
  kEofBeforeSequence,
  kParseError,
  kPrematureEof
};

struct Sequence
{
  std::vector <int> items;
};

constexpr int kExitOk = 0;
constexpr int kExitNoMemory = 1;
constexpr int kExitParseError = 2;
constexpr int kExitNoElements = 3;
constexpr int kExitBadArgs = 4;
constexpr int kExitUnknownTrait = 5;
constexpr int kExitEmptyInput = 6;
constexpr int kExitPrematureEof = 7;

alekseev::Trait parseTrait(const char* trait);
bool isKnownTrait(const char* trait);
alekseev::ReadStatus readSequence(
    std::istream& input,
    alekseev::Sequence& sequence,
    bool& saw_any_token);

}  // namespace alekseev

int main(int argc, char* argv[])
{
  try
  {
    if (argc != 2)
    {
      std::cerr << "Expected exactly one command line argument: trait" << std::endl;
      return alekseev::kExitBadArgs;
    }

    const char* trait_str = argv[1];

    if (!alekseev::isKnownTrait(trait_str))
    {
      std::cerr << "Unknown trait" << std::endl;
      return alekseev::kExitUnknownTrait;
    }

    const alekseev::Trait trait = alekseev::parseTrait(trait_str);

    if (trait == alekseev::Trait::kNotSupported)
    {
      std::cout << "<NOT SUPPORT>" << std::endl;
      return alekseev::kExitOk;
    }

    bool saw_any_token = false;
    bool saw_any_element = false;
    std::size_t total = 0;

    while (true)
    {
      alekseev::Sequence sequence;
      const alekseev::ReadStatus status =
          alekseev::readSequence(std::cin, sequence, saw_any_token);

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
        std::cerr << "Unexpected EOF while reading sequence elements" << std::endl;
        return alekseev::kExitPrematureEof;
      }

      if (!sequence.items.empty())
      {
        saw_any_element = true;
      }

      if (trait == alekseev::Trait::kSize)
      {
        total += sequence.items.size();
      }
      else if (trait == alekseev::Trait::kPositive)
      {
        for (const int value : sequence.items)
        {
          if (value > 0)
          {
            ++total;
          }
        }
      }
      else if (trait == alekseev::Trait::kNegative)
      {
        for (const int value : sequence.items)
        {
          if (value < 0)
          {
            ++total;
          }
        }
      }
      else
      {
        long long sum = 0;
        for (const int value : sequence.items)
        {
          sum += value;
        }
        if (sum < 61)
        {
          ++total;
        }
      }

    }

    if (!saw_any_token)
    {
      std::cerr << "Input is empty" << std::endl;
      return alekseev::kExitEmptyInput;
    }

    if (!saw_any_element)
    {
      std::cerr << "No elements provided" << std::endl;
      return alekseev::kExitNoElements;
    }

    std::cout << total << std::endl;
    return alekseev::kExitOk;
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Failed to allocate memory" << std::endl;
    return alekseev::kExitNoMemory;
  }
}

namespace alekseev
{

bool isKnownTrait(const char* trait)
{
  if (std::strcmp(trait, "size") == 0)
  {
    return true;
  }
  if (std::strcmp(trait, "median") == 0)
  {
    return true;
  }
  if (std::strcmp(trait, "maxln") == 0)
  {
    return true;
  }
  if (std::strcmp(trait, "maxseq") == 0)
  {
    return true;
  }
  if (std::strcmp(trait, "minln") == 0)
  {
    return true;
  }
  if (std::strcmp(trait, "minseq") == 0)
  {
    return true;
  }
  if (std::strcmp(trait, "negative") == 0)
  {
    return true;
  }
  if (std::strcmp(trait, "positive") == 0)
  {
    return true;
  }
  if (std::strcmp(trait, "medianln") == 0)
  {
    return true;
  }
  if (std::strcmp(trait, "empty") == 0)
  {
    return true;
  }
  if (std::strcmp(trait, "sum-negative") == 0)
  {
    return true;
  }
  if (std::strcmp(trait, "sum-positive") == 0)
  {
    return true;
  }
  if (std::strcmp(trait, "average") == 0)
  {
    return true;
  }
  if (std::strcmp(trait, "sigma") == 0)
  {
    return true;
  }
  if (std::strcmp(trait, "dobsov") == 0)
  {
    return true;
  }
  if (std::strcmp(trait, "all") == 0)
  {
    return true;
  }
  return false;
}

alekseev::Trait parseTrait(const char* trait)
{
  if (std::strcmp(trait, "size") == 0)
  {
    return alekseev::Trait::kSize;
  }
  if (std::strcmp(trait, "positive") == 0)
  {
    return alekseev::Trait::kPositive;
  }
  if (std::strcmp(trait, "negative") == 0)
  {
    return alekseev::Trait::kNegative;
  }
  if (std::strcmp(trait, "dobsov") == 0)
  {
    return alekseev::Trait::kDobsov;
  }
  return alekseev::Trait::kNotSupported;
}

namespace
{

bool readToken(std::istream& input, std::string& token)
{
  token.clear();
  return static_cast <bool>(input >> token);
}

bool parseLongLong(const std::string& token, long long& value)
{
  errno = 0;
  char* end = nullptr;
  const char* begin = token.c_str();
  const long long parsed = std::strtoll(begin, &end, 10);

  if (errno != 0)
  {
    return false;
  }

  if (end == begin)
  {
    return false;
  }

  if (*end != '\0')
  {
    return false;
  }

  value = parsed;
  return true;
}

bool parseInt(const std::string& token, int& value)
{
  long long parsed_ll = 0;
  if (!parseLongLong(token, parsed_ll))
  {
    return false;
  }

  if (parsed_ll < static_cast <long long>(std::numeric_limits <int>::min()))
  {
    return false;
  }

  if (parsed_ll > static_cast <long long>(std::numeric_limits <int>::max()))
  {
    return false;
  }

  value = static_cast <int>(parsed_ll);
  return true;
}

}

alekseev::ReadStatus readSequence(
    std::istream& input,
    alekseev::Sequence& sequence,
    bool& saw_any_token)
{
  std::string token;
  if (!readToken(input, token))
  {
    if (input.eof())
    {
      return alekseev::ReadStatus::kEofBeforeSequence;
    }
    return alekseev::ReadStatus::kParseError;
  }

  saw_any_token = true;

  long long size_ll = 0;
  if (!parseLongLong(token, size_ll))
  {
    return alekseev::ReadStatus::kParseError;
  }

  if (size_ll < 0)
  {
    return alekseev::ReadStatus::kParseError;
  }

  if (size_ll > static_cast <long long>(std::numeric_limits <std::size_t>::max()))
  {
    return alekseev::ReadStatus::kParseError;
  }

  const std::size_t size = static_cast <std::size_t>(size_ll);
  sequence.items.clear();
  sequence.items.reserve(size);

  for (std::size_t i = 0; i < size; ++i)
  {
    if (!readToken(input, token))
    {
      if (input.eof())
      {
        return alekseev::ReadStatus::kPrematureEof;
      }
      return alekseev::ReadStatus::kParseError;
    }

    int value = 0;
    if (!parseInt(token, value))
    {
      return alekseev::ReadStatus::kParseError;
    }

    sequence.items.push_back(value);
  }

  return alekseev::ReadStatus::kOk;
}

}
