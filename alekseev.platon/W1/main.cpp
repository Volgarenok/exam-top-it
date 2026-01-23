#include <iostream>
#include <string>
#include <vector>

namespace
{

enum class Trait
{
  kSize,
  kPositive,
  kNegative,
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
ReadStatus readSequence(std::istream& input, Sequence& sequence, bool& saw_any_token);
std::size_t countPositive(const Sequence& sequence);
std::size_t countNegative(const Sequence& sequence);
std::size_t computeTrait(const Sequence& sequence, Trait trait);

}

int main(int argc, char* argv[])
{
  if (argc != 2)
  {
    std::cerr << "Expected exactly one command line argument: trait" << std::endl;
    return kExitBadArgs;
  }

  const std::string trait_str = argv[1];
  const Trait trait = parseTrait(trait_str);

  if (trait == Trait::kNotSupported)
  {
    std::cout << "<NOT SUPPORT>" << std::endl;
    return kExitOk;
  }

  (void)trait;

  std::cout << "<NOT SUPPORT>" << std::endl;
  return kExitOk;
}

namespace
{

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
  return Trait::kNotSupported;
}

ReadStatus readSequence(std::istream& input, Sequence& sequence, bool& saw_any_token)
{
  (void)input;
  (void)sequence;
  (void)saw_any_token;
  return ReadStatus::kEofBeforeSequence;
}

std::size_t countPositive(const Sequence& sequence)
{
  (void)sequence;
  return 0;
}

std::size_t countNegative(const Sequence& sequence)
{
  (void)sequence;
  return 0;
}

std::size_t computeTrait(const Sequence& sequence, Trait trait)
{
  (void)sequence;
  (void)trait;
  return 0;
}

}
