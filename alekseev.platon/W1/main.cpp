#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace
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

Trait parseTrait(const std::string& trait);
bool isKnownTrait(const std::string& trait);
ReadStatus readSequence(std::istream& input, Sequence& sequence, bool& saw_any_token);

}

int main(int argc, char* argv[])
{
  try
  {
    if (argc != 2)
    {
      std::cerr << "Expected exactly one command line argument: trait" << std::endl;
      return kExitBadArgs;
    }

    const std::string trait_str = argv[1];

    if (!isKnownTrait(trait_str))
    {
      std::cerr << "Unknown trait" << std::endl;
      return kExitUnknownTrait;
    }

    const Trait trait = parseTrait(trait_str);

    if (trait == Trait::kNotSupported)
    {
      std::cout << "<NOT SUPPORT>" << std::endl;
      return kExitOk;
    }

    bool saw_any_token = false;
    bool saw_any_element = false;
    std::size_t total = 0;

    while (true)
    {
      Sequence sequence;
      const ReadStatus status = readSequence(std::cin, sequence, saw_any_token);

      if (status == ReadStatus::kEofBeforeSequence)
      {
        break;
      }

      if (status == ReadStatus::kParseError)
      {
        std::cerr << "Failed to parse input number" << std::endl;
        return kExitParseError;
      }

      if (status == ReadStatus::kPrematureEof)
      {
        std::cerr << "Unexpected EOF while reading sequence elements" << std::endl;
        return kExitPrematureEof;
      }

      if (!sequence.items.empty())
      {
        saw_any_element = true;
      }

      if (trait == Trait::kSize)
      {
        total += sequence.items.size();
      }
      else if (trait == Trait::kPositive)
      {
        for (const int value : sequence.items)
        {
          if (value > 0)
          {
            ++total;
          }
        }
      }
      else if (trait == Trait::kNegative)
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
      return kExitEmptyInput;
    }

    if (!saw_any_element)
    {
      std::cerr << "No elements provided" << std::endl;
      return kExitNoElements;
    }

    std::cout << total << std::endl;
    return kExitOk;
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Failed to allocate memory" << std::endl;
    return kExitNoMemory;
  }
}

namespace
{

bool isKnownTrait(const std::string& trait)
{
  if (trait == "size")
  {
    return true;
  }
  if (trait == "median")
  {
    return true;
  }
  if (trait == "maxln")
  {
    return true;
  }
  if (trait == "maxseq")
  {
    return true;
  }
  if (trait == "minln")
  {
    return true;
  }
  if (trait == "minseq")
  {
    return true;
  }
  if (trait == "negative")
  {
    return true;
  }
  if (trait == "positive")
  {
    return true;
  }
  if (trait == "medianln")
  {
    return true;
  }
  if (trait == "empty")
  {
    return true;
  }
  if (trait == "sum-negative")
  {
    return true;
  }
  if (trait == "sum-positive")
  {
    return true;
  }
  if (trait == "average")
  {
    return true;
  }
  if (trait == "sigma")
  {
    return true;
  }
  if (trait == "dobsov")
  {
    return true;
  }
  if (trait == "all")
  {
    return true;
  }
  return false;
}

Trait parseTrait(const std::string& trait)
{
  if (trait == "size")
  {
    return Trait::kSize;
  }
  if (trait == "positive")
  {
    return Trait::kPositive;
  }
  if (trait == "negative")
  {
    return Trait::kNegative;
  }
  if (trait == "dobsov")
  {
    return Trait::kDobsov;
  }
  return Trait::kNotSupported;
}

ReadStatus readSequence(std::istream& input, Sequence& sequence, bool& saw_any_token)
{
  long long size_ll = 0;
  if (!(input >> size_ll))
  {
    if (input.eof())
    {
      return ReadStatus::kEofBeforeSequence;
    }
    return ReadStatus::kParseError;
  }

  saw_any_token = true;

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
    int value = 0;
    if (!(input >> value))
    {
      if (input.eof())
      {
        return ReadStatus::kPrematureEof;
      }
      return ReadStatus::kParseError;
    }
    sequence.items.push_back(value);
  }

  return ReadStatus::kOk;
}

}
