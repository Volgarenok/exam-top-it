#include <cstdlib>
#include <iostream>
#include <fstream>
#include <cstring>
#include <cmath>

namespace krivoshapov
{
  struct Sequence
  {
    int size;
    int *data;
  };

  struct Node
  {
    Sequence seq;
    Node *next;
  };

  Sequence readSequence(std::istream &input)
  {
    Sequence seq;
    seq.size = 0;
    seq.data = nullptr;
    int n;
    if (!(input >> n))
    {
      if (input.eof())
      {
        seq.size = -1;
      }
      else
      {
        seq.size = -4;
      }
      return seq;
    }
    if (n < 0)
    {
      seq.size = -2;
      return seq;
    }
    if (n == 0)
    {
      seq.size = 0;
      seq.data = nullptr;
      return seq;
    }
    seq.size = n;
    seq.data = new int[n];
    for (int i = 0; i < n; ++i)
    {
      if (!(input >> seq.data[i]))
      {
        delete[] seq.data;
        if (input.eof())
        {
          seq.size = -5;
        }
        else
        {
          seq.size = -3;
        }
        seq.data = nullptr;
        return seq;
      }
    }
    return seq;
  }

  void writeSequence(std::ostream &output, const Sequence &seq)
  {
    if (seq.size <= 0)
    {
      output << 0 << '\n';
      return;
    }
    output << seq.size;
    for (int i = 0; i < seq.size; ++i)
    {
      output << ' ' << seq.data[i];
    }
    output << '\n';
  }

  void addSequence(Node *&head, const Sequence &seq)
  {
    Node *newNode = new Node;
    newNode->seq.size = seq.size;
    if (seq.size > 0)
    {
      newNode->seq.data = new int[seq.size];
      for (int i = 0; i < seq.size; ++i)
      {
        newNode->seq.data[i] = seq.data[i];
      }
    }
    else
    {
      newNode->seq.data = nullptr;
    }
    newNode->next = head;
    head = newNode;
  }

  void freeList(Node *head)
  {
    while (head != nullptr)
    {
      Node *temp = head;
      head = head->next;
      delete[] temp->seq.data;
      delete temp;
    }
  }

  int calculateSize(Node *head)
  {
    int total = 0;
    Node *current = head;
    while (current != nullptr)
    {
      total += current->seq.size;
      current = current->next;
    }
    return total;
  }

  int compareInt(const void *a, const void *b)
  {
    return *(const int *)a - *(const int *)b;
  }

  double calculateMedian(Node *head)
  {
    int totalSize = calculateSize(head);
    if (totalSize == 0)
    {
      return 0.0;
    }
    int *all = new int[totalSize];
    int idx = 0;
    Node *cur = head;
    while (cur != nullptr)
    {
      for (int i = 0; i < cur->seq.size; ++i)
      {
        all[idx++] = cur->seq.data[i];
      }
      cur = cur->next;
    }
    qsort(all, totalSize, sizeof(int), compareInt);
    double median;
    if (totalSize % 2 == 0)
    {
      median = (all[totalSize / 2 - 1] + all[totalSize / 2]) / 2.0;
    }
    else
    {
      median = all[totalSize / 2];
    }
    delete[] all;
    return median;
  }

  const Sequence *findMaxSequence(Node *head)
  {
    const Sequence *maxSeq = nullptr;
    int maxSize = -1;
    Node *cur = head;
    while (cur != nullptr)
    {
      if (cur->seq.size > maxSize)
      {
        maxSize = cur->seq.size;
        maxSeq = &cur->seq;
      }
      cur = cur->next;
    }
    return maxSeq;
  }

  const Sequence *findMinSequence(Node *head)
  {
    const Sequence *minSeq = nullptr;
    int minSize = -1;
    Node *cur = head;
    while (cur != nullptr)
    {
      if (cur->seq.size > 0 && (minSize == -1 || cur->seq.size < minSize))
      {
        minSize = cur->seq.size;
        minSeq = &cur->seq;
      }
      cur = cur->next;
    }
    return minSeq;
  }

  void outputSequence(std::ostream &out, const Sequence *seq)
  {
    if (seq == nullptr || seq->size <= 0)
    {
      out << 0 << std::endl;
      return;
    }
    out << seq->size;
    for (int i = 0; i < seq->size; ++i)
    {
      out << ' ' << seq->data[i];
    }
    out << std::endl;
  }

  int countNegative(Node *head)
  {
    int count = 0;
    Node *cur = head;
    while (cur != nullptr)
    {
      for (int i = 0; i < cur->seq.size; ++i)
      {
        if (cur->seq.data[i] < 0)
        {
          ++count;
        }
      }
      cur = cur->next;
    }
    return count;
  }

  int countPositive(Node *head)
  {
    int count = 0;
    Node *cur = head;
    while (cur != nullptr)
    {
      for (int i = 0; i < cur->seq.size; ++i)
      {
        if (cur->seq.data[i] > 0)
        {
          ++count;
        }
      }
      cur = cur->next;
    }
    return count;
  }
}

int main(int argc, char *argv[])
{
  if (argc < 3)
  {
    std::cerr << "Usage: " << argv[0] << " trait output input1 ..." << std::endl;
    return 4;
  }

  const char *trait = argv[1];
  const char *outFileName = argv[2];

  std::ofstream outFile(outFileName);
  if (!outFile.is_open())
  {
    std::cerr << "Error: cannot open output file" << std::endl;
    return 11;
  }

  krivoshapov::Node *sequences = nullptr;
  bool hasNonEmpty = false;
  int sequenceCount = 0;

  for (int i = 3; i < argc; ++i)
  {
    const char *inFileName = argv[i];
    std::ifstream inFile(inFileName);
    if (!inFile.is_open())
    {
      std::cerr << "Error: cannot open input file" << std::endl;
      krivoshapov::freeList(sequences);
      return 11;
    }

    bool fileHasSeq = false;
    bool first = true;
    while (true)
    {
      krivoshapov::Sequence seq = krivoshapov::readSequence(inFile);
      if (first)
      {
        first = false;
        if (seq.size == -1)
        {
          std::cerr << "Error: empty file" << std::endl;
          krivoshapov::freeList(sequences);
          return 12;
        }
      }

      if (seq.size == -1)
      {
        break;
      }
      if (seq.size == -2 || seq.size == -4 || seq.size == -3)
      {
        std::cerr << "Error: invalid number format" << std::endl;
        krivoshapov::freeList(sequences);
        if (seq.data != nullptr)
        {
          delete[] seq.data;
        }
        return 2;
      }
      if (seq.size == -5)
      {
        std::cerr << "Error: incomplete sequence" << std::endl;
        krivoshapov::freeList(sequences);
        if (seq.data != nullptr)
        {
          delete[] seq.data;
        }
        return 13;
      }

      ++sequenceCount;
      fileHasSeq = true;
      if (seq.size > 0)
      {
        hasNonEmpty = true;
      }

      krivoshapov::writeSequence(outFile, seq);
      krivoshapov::addSequence(sequences, seq);
      delete[] seq.data;
    }
    inFile.close();
  }

  if (!hasNonEmpty)
  {
    std::cerr << "Error: no non‑empty sequences" << std::endl;
    krivoshapov::freeList(sequences);
    return 3;
  }

  if (std::strcmp(trait, "size") == 0)
  {
    std::cout << krivoshapov::calculateSize(sequences) << std::endl;
  }
  else if (std::strcmp(trait, "median") == 0)
  {
    std::cout << krivoshapov::calculateMedian(sequences) << std::endl;
  }
  else if (std::strcmp(trait, "maxseq") == 0)
  {
    krivoshapov::outputSequence(std::cout, krivoshapov::findMaxSequence(sequences));
  }
  else if (std::strcmp(trait, "minseq") == 0)
  {
    krivoshapov::outputSequence(std::cout, krivoshapov::findMinSequence(sequences));
  }
  else if (std::strcmp(trait, "negative") == 0)
  {
    std::cout << krivoshapov::countNegative(sequences) << std::endl;
  }
  else if (std::strcmp(trait, "positive") == 0)
  {
    std::cout << krivoshapov::countPositive(sequences) << std::endl;
  }
  else if (std::strcmp(trait, "all") == 0)
  {
    std::cout << "size: " << krivoshapov::calculateSize(sequences) << std::endl;
    std::cout << "median: " << krivoshapov::calculateMedian(sequences) << std::endl;
    std::cout << "negative: " << krivoshapov::countNegative(sequences) << std::endl;
    std::cout << "positive: " << krivoshapov::countPositive(sequences) << std::endl;
  }
  else
  {
    std::cout << "<NOT SUPPORT>" << std::endl;
  }

  krivoshapov::freeList(sequences);
  outFile.close();
  return 0;
}
