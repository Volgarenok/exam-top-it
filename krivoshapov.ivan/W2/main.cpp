#include <iostream>
#include <fstream>
#include <cstring>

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
      seq.size = -1;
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
      return seq;
    }

    seq.size = n;
    seq.data = new int[n];
    for (int i = 0; i < n; ++i)
    {
      input >> seq.data[i];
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

    krivoshapov::Sequence seq = krivoshapov::readSequence(inFile);
    krivoshapov::writeSequence(outFile, seq);
    krivoshapov::addSequence(sequences, seq);
    delete[] seq.data;

    inFile.close();
  }

  if (std::strcmp(trait, "size") == 0)
  {
    std::cout << krivoshapov::calculateSize(sequences) << std::endl;
  }
  else
  {
    std::cout << "<NOT SUPPORT>" << std::endl;
  }

  krivoshapov::freeList(sequences);
  outFile.close();
  return 0;
}
