#ifndef ALEKSEEV_PLATON_COMMON_SEQUENCE_IO_HPP
#define ALEKSEEV_PLATON_COMMON_SEQUENCE_IO_HPP

#include <iosfwd>
#include <string>
#include <vector>

namespace alekseev
{

enum class Trait
{
  kSize,
  kMedian,
  kMaxln,
  kMaxseq,
  kMinln,
  kMinseq,
  kNegative,
  kPositive,
  kMedianln,
  kEmpty,
  kSumNegative,
  kSumPositive,
  kAverage,
  kSigma,
  kDobsov,
  kAll,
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

bool isKnownTrait(const char* trait);
Trait parseTrait(const char* trait);

ReadStatus readSequenceWithSize(
    std::istream& input,
    Sequence& sequence,
    bool& saw_any_token);

std::string formatSequenceLine(const Sequence& sequence);

}  // namespace alekseev

#endif  // ALEKSEEV_PLATON_COMMON_SEQUENCE_IO_HPP
