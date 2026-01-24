#include <cerrno>
#include <cstdlib>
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
constexpr int kExitBadInputOrArgs = 1;
constexpr int kExitInternalError = 2;

bool isKnownTrait(const char* trait);
alekseev::Trait parseTrait(const char* trait);

alekseev::ReadStatus readSequence(
    std::istream& input,
    alekseev::Sequence& sequence,
    bool& saw_any_token);

}

int main(int argc, char* argv[])
{
  try
  {
    if (argc != 2)
    {
      std::cerr << "Expected exactly one command line argument: trait" << std::endl;
      return alekseev::kExitBadInputOrArgs;
    }

    const char* traitStr = argv[1];

    if (!alekseev::isKnownTrait(traitStr))
    {
      std::cerr << "Unknown trait" << std::endl;
      return alekseev::kExitBadInputOrArgs;
    }

    const alekseev::Trait trait = alekseev::parseTrait(traitStr);

    if (trait == alekseev::Trait::kNotSupported)
    {
      std::cout << "<NOT SUPPORT>" << std::endl;
      return alekseev::kExitOk;
    }

    bool sawAnyToken = false;
    bool sawAnyElement = false;
    std::size_t total = 0;

    while (true)
    {
      alekseev::Sequence sequence;

      const alekseev::ReadStatus status =
          alekseev::readSequence(std::cin, sequence, sawAnyToken);

      if (status == alekseev::ReadStatus::kEofBeforeSequence)
      {
        break;
      }

      if (status == alekseev::ReadStatus::kParseError)
      {
        std::cerr << "Failed to parse input number" << std::endl;
        return alekseev::kExitBadInputOrArgs;
      }

      if (status == alekseev::ReadStatus::kPrematureEof)
      {
        std::cerr << "Unexpected EOF while reading sequence elements" << std::endl;
        return alekseev::kExitBadInputOrArgs;
      }

      if (!sequence.items.empty())
      {
        sawAnyElement = true;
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
      else if (trait == alekseev::Trait::kDobsov)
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

    if (!sawAnyToken)
    {
      std::cerr << "Input is empty" << std::endl;
      return alekseev::kExitBadInputOrArgs;
    }

    if (!sawAnyElement)
    {
      std::cerr << "No elements provided" << std::endl;
      return alekseev::kExitBadInputOrArgs;
    }

    std::cout << total << std::endl;
    return alekseev::kExitOk;
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Failed to allocate memory" << std::endl;
    return alekseev::kExitInternalError;
  }
}

namespace alekseev
{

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
  long long parsed = 0;

  if (!parseLongLong(token, parsed))
  {
    return false;
  }

  const long long minValue =
      static_cast <long long>(std::numeric_limits <int>::min());
  const long long maxValue =
      static_cast <long long>(std::numeric_limits <int>::max());

  if (parsed < minValue)
  {
    return false;
  }

  if (parsed > maxValue)
  {
    return false;
  }

  value = static_cast <int>(parsed);
  return true;
}

}

bool isKnownTrait(const char* trait)
{
  if (std::strcmp(trait, "size") == 0)
  {
    return true;
  }

  if (std::strcmp(trait, "positive") == 0)
  {
    return true;
  }

  if (std::strcmp(trait, "negative") == 0)
  {
    return true;
  }

  if (std::strcmp(trait, "dobsov") == 0)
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

  long long sizeLl = 0;
  if (!parseLongLong(token, sizeLl))
  {
    return alekseev::ReadStatus::kParseError;
  }

  if (sizeLl < 0)
  {
    return alekseev::ReadStatus::kParseError;
  }

  const long long maxSize =
      static_cast <long long>(std::numeric_limits <std::size_t>::max());

  if (sizeLl > maxSize)
  {
    return alekseev::ReadStatus::kParseError;
  }

  const std::size_t size = static_cast <std::size_t>(sizeLl);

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
