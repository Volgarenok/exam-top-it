#include <iostream>
#include <cstdlib>
#include <cstring>

namespace borisov
{

enum ErrorCode
{
  SUCCESS = 0,
  MEMORY_ERROR = 1,
  PARSE_ERROR = 2,
  NO_ELEMENTS = 3,
  INVALID_ARGS = 4,
  UNKNOWN_TRAIT = 5,
  EMPTY_INPUT = 6,
  INSUFFICIENT_DATA = 7
};

struct Sequence
{
  int* data;
  int size;
  Sequence* next;
};

struct SequenceList
{
  Sequence* head;
  Sequence* tail;
  int totalSequences;
  int totalElements;
};

void initSequenceList(SequenceList* list)
{
  list->head = nullptr;
  list->tail = nullptr;
  list->totalSequences = 0;
  list->totalElements = 0;
}

void clearSequenceList(SequenceList* list)
{
  Sequence* current = list->head;
  
  while (current != nullptr)
  {
    Sequence* next = current->next;
    delete[] current->data;
    delete current;
    current = next;
  }
  
  list->head = nullptr;
  list->tail = nullptr;
  list->totalSequences = 0;
  list->totalElements = 0;
}

Sequence* createSequence(SequenceList* list, int size)
{
  Sequence* seq = new (std::nothrow) Sequence;
  
  if (!seq)
  {
    return nullptr;
  }
  
  seq->data = new (std::nothrow) int[size];
  
  if (!seq->data)
  {
    delete seq;
    return nullptr;
  }
  
  seq->size = size;
  seq->next = nullptr;
  list->totalElements += size;
  
  if (!list->head)
  {
    list->head = seq;
    list->tail = seq;
  }
  else
  {
    list->tail->next = seq;
    list->tail = seq;
  }
  
  list->totalSequences++;
  return seq;
}

Sequence* getHead(const SequenceList* list)
{
  return list->head;
}

int getTotalSequences(const SequenceList* list)
{
  return list->totalSequences;
}

int getTotalElements(const SequenceList* list)
{
  return list->totalElements;
}

bool hasElements(const SequenceList* list)
{
  return list->totalElements > 0;
}


void printError(const char* message, ErrorCode code)
{
  std::cerr << "Error: " << message << std::endl;
  std::exit(code);
}

const char* validateArguments(int argc, char* argv[])
{
  if (argc != 2)
  {
    printError("Invalid number of arguments. Usage: ./lab trait", INVALID_ARGS);
  }
  return argv[1];
}

ErrorCode readSequences(SequenceList* sequences)
{
  bool emptyInput = true;
  int seqSize;
  
  while (std::cin >> seqSize)
  {
    emptyInput = false;
    
    if (seqSize < 0)
    {
      return PARSE_ERROR;
    }
    
    Sequence* seq = createSequence(sequences, seqSize);
    
    if (!seq)
    {
      return MEMORY_ERROR;
    }
    
    for (int i = 0; i < seqSize; i++)
    {
      if (!(std::cin >> seq->data[i]))
      {
        if (std::cin.eof())
        {
          return INSUFFICIENT_DATA;
        }
        return PARSE_ERROR;
      }
    }
  }
  
  if (std::cin.bad())
  {
    return PARSE_ERROR;
  }
  
  if (emptyInput)
  {
    return EMPTY_INPUT;
  }
  
  if (!hasElements(sequences))
  {
    return NO_ELEMENTS;
  }
  
  return SUCCESS;
}

int calculateSize(const SequenceList* sequences)
{
  return getTotalElements(sequences);
}

int calculateNegative(const SequenceList* sequences)
{
  int count = 0;
  Sequence* current = getHead(sequences);
  
  while (current != nullptr)
  {
    for (int i = 0; i < current->size; i++)
    {
      if (current->data[i] < 0)
      {
        count++;
      }
    }
    current = current->next;
  }
  
  return count;
}

int calculatePositive(const SequenceList* sequences)
{
  int count = 0;
  Sequence* current = getHead(sequences);
  
  while (current != nullptr)
  {
    for (int i = 0; i < current->size; i++)
    {
      if (current->data[i] > 0)
      {
        count++;
      }
    }
    current = current->next;
  }
  
  return count;
}

void printTraitResult(const char* trait, const SequenceList* sequences)
{
  if (std::strcmp(trait, "size") == 0)
  {
    std::cout << calculateSize(sequences) << std::endl;
  }
  else if (std::strcmp(trait, "negative") == 0)
  {
    std::cout << calculateNegative(sequences) << std::endl;
  }
  else if (std::strcmp(trait, "positive") == 0)
  {
    std::cout << calculatePositive(sequences) << std::endl;
  }
  else
  {
    std::cout << "<NOT SUPPORT>" << std::endl;
    printError("Unknown trait", UNKNOWN_TRAIT);
  }
}
}

int main(int argc, char* argv[])
{
  using namespace borisov;
  
  const char* trait = validateArguments(argc, argv);
  
  SequenceList sequences;
  initSequenceList(&sequences);
  
  ErrorCode error = readSequences(&sequences);
  
  if (error != SUCCESS)
  {
    const char* messages[] = {
      "Success",
      "Memory allocation failed",
      "Invalid input format",
      "No elements in sequences",
      "Invalid arguments",
      "Unknown trait",
      "Empty input",
      "Insufficient data"
    };
    clearSequenceList(&sequences);
    printError(messages[error], error);
  }
  
  printTraitResult(trait, &sequences);
  
  clearSequenceList(&sequences);
  
  return SUCCESS;
}
