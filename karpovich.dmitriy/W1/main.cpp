#include <iostream>
#include <cstring>
#include <cctype>
#include <cstdlib>

namespace karpovich
{
  int readInt(std::istream &input, int &value);
  void printNegative(int *data, int n);
  void printSize(int total);
  int process(const char *trait, int *data, int total);
  void printPositive(int *data, int n);
}

int main(int argc, char **argv)
{
  if (argc != 2) {
    std::cerr << "Invalid number of arguments\n";
    return 4;
  }
  const char *trait = argv[1];
  int capS = 16;
  int capD = 64;
  int *sizes = new int[capS]();
  int *starts = new int[capS]();
  int *data = new int[capD]();
  int total = 0;
  int seqs = 0;
  bool error = false;

  while (!error) {
    int n;
    if (!karpovich::readInt(std::cin, n)) {
      if (std::cin.eof())
        break;
      error = true;
      break;
    }
    if (seqs >= capS) {
      int newCap = capS * 2;
      int *ns = new int[newCap]();
      int *nt = new int[newCap]();
      if (!ns || !nt) {
        delete[] ns;
        delete[] nt;
        error = true;
        break;
      }
      for (int i = 0; i < seqs; ++i) {
        ns[i] = sizes[i];
        nt[i] = starts[i];
      }
      delete[] sizes;
      delete[] starts;
      sizes = ns;
      starts = nt;
      capS = newCap;
    }
    sizes[seqs] = n;
    starts[seqs] = total;
    if (n > 0) {
      if (total + n > capD) {
        while (capD < total + n)
          capD *= 2;
        int *nd = new int[capD]();
        if (!nd) {
          error = true;
          break;
        }
        for (int i = 0; i < total; ++i) {
          nd[i] = data[i];
        }
        delete[] data;
        data = nd;
      }
      for (int i = 0; i < n; ++i) {
        if (!karpovich::readInt(std::cin, data[total + i])) {
          error = true;
          break;
        }
      }
      if (error)
        break;
    }
    total += n;
    ++seqs;
  }

  if (error) {
    std::cerr << "Input format error\n";
    delete[] sizes;
    delete[] starts;
    delete[] data;
    return 2;
  }

  if (seqs == 0) {
    std::cerr << "No input sequences\n";
    delete[] sizes;
    delete[] starts;
    delete[] data;
    return 6;
  }

  if (total == 0) {
    std::cerr << "Total data size is zero\n";
    delete[] sizes;
    delete[] starts;
    delete[] data;
    return 3;
  }

  int ok = karpovich::process(trait, data, total);
  delete[] sizes;
  delete[] starts;
  delete[] data;

  if (!ok) {
    std::cerr << "Unsupported trait\n";
    std::cout << "<NOT SUPPORT>\n";
    return 5;
  }
  return 0;
}

int karpovich::readInt(std::istream &input, int &value)
{
  if (!(input >> value)) {
    return 0;
  }
  return 1;
}

void karpovich::printSize(int total)
{
  std::cout << total << '\n';
}

void karpovich::printNegative(int *data, int n)
{
  int cnt = 0;
  for (int i = 0; i < n; ++i) {
    if (data[i] < 0) {
      ++cnt;
    }
  }
  std::cout << cnt << '\n';
}

void karpovich::printPositive(int *data, int n)
{
  int cnt = 0;
  for (int i = 0; i < n; ++i) {
    if (data[i] > 0) {
      ++cnt;
    }
  }
  std::cout << cnt << '\n';
}

int karpovich::process(const char *trait, int *data, int total)
{
  if (total == 0) {
    return 0;
  }
  if (std::strcmp(trait, "size") == 0) {
    printSize(total);
    return 1;
  }
  if (std::strcmp(trait, "negative") == 0) {
    printNegative(data, total);
    return 1;
  }
  if (std::strcmp(trait, "positive") == 0) {
    printPositive(data, total);
    return 1;
  }
  if (std::strcmp(trait, "all") == 0) {
    printNegative(data, total);
    printPositive(data, total);
    printSize(total);
    return 1;
  }
  return 0;
}
