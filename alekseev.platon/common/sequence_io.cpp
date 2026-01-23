#include <sequence_io.hpp>

#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <sstream>
#include <string>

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

}  // namespace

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

Trait parseTrait(const char* trait)
{
  if (std::strcmp(trait, "size") == 0)
  {
    return Trait::kSize;
  }
  if (std::strcmp(trait, "median") == 0)
  {
    return Trait::kMedian;
  }
  if (std::strcmp(trait, "maxln") == 0)
  {
    return Trait::kMaxln;
  }
  if (std::strcmp(trait, "maxseq") == 0)
  {
    return Trait::kMaxseq;
  }
  if (std::strcmp(trait, "minln") == 0)
  {
    return Trait::kMinln;
  }
  if (std::strcmp(trait, "minseq") == 0)
  {
    return Trait::kMinseq;
  }
  if (std::strcmp(trait, "negative") == 0)
  {
    return Trait::kNegative;
  }
  if (std::strcmp(trait, "positive") == 0)
  {
    return Trait::kPositive;
  }
  if (std::strcmp(trait, "medianln") == 0)
  {
    return Trait::kMedianln;
  }
  if (std::strcmp(trait, "empty") == 0)
  {
    return Trait::kEmpty;
  }
  if (std::strcmp(trait, "sum-negative") == 0)
  {
    return Trait::kSumNegative;
  }
  if (std::strcmp(trait, "sum-positive") == 0)
  {
    return Trait::kSumPositive;
  }
  if (std::strcmp(trait, "average") == 0)
  {
    return Trait::kAverage;
  }
  if (std::strcmp(trait, "sigma") == 0)
  {
    return Trait::kSigma;
  }
  if (std::strcmp(trait, "dobsov") == 0)
  {
    return Trait::kDobsov;
  }
  if (std::strcmp(trait, "all") == 0)
  {
    return Trait::kAll;
  }

  return Trait::kNotSupported;
}

ReadStatus readSequenceWithSize(
    std::istream& input,
    Sequence& sequence,
    bool& saw_any_token)
{
  std::string token;
  if (!readToken(input, token))
  {
    if (input.eof())
    {
      return ReadStatus::kEofBeforeSequence;
    }
    return ReadStatus::kParseError;
  }

  saw_any_token = true;

  long long size_ll = 0;
  if (!parseLongLong(token, size_ll))
  {
    return ReadStatus::kParseError;
  }

  if (size_ll < 0)
  {
    return ReadStatus::kParseError;
  }

  if (size_ll > static_cast <long long>(std::numeric_limits <std::size_t>::max()))
  {
    return ReadStatus::kParseError;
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
        return ReadStatus::kPrematureEof;
      }
      return ReadStatus::kParseError;
    }

    int value = 0;
    if (!parseInt(token, value))
    {
      return ReadStatus::kParseError;
    }

    sequence.items.push_back(value);
  }

  return ReadStatus::kOk;
}

std::string formatSequenceLine(const Sequence& sequence)
{
  std::ostringstream out;
  for (std::size_t i = 0; i < sequence.items.size(); ++i)
  {
    if (i != 0)
    {
      out << ' ';
    }
    out << sequence.items[i];
  }
  return out.str();
}

}  // namespace alekseev
