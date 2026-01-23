#include <iostream>
#include <cstring>
#include <cctype>
#include <cstdlib>
#include <algorithm>
#include <cmath>

namespace karpovich
{
  int readInt(std::istream &input, int &value);
  void printNegative(int *data, int n);
  void printSize(int total);
  int process(const char *trait, int *data, int total, int *sizes, int seqs);
  void printPositive(int *data, int n);
  void printMedian(int *data, int n);
  void printMaxln(int *sizes, int seqs);
  void printMaxseq(int *data, int *sizes, int seqs);
  void printMinln(int *sizes, int seqs);
  void printMinseq(int *data, int *sizes, int seqs);
  void printMedianln(int *sizes, int seqs);
  void printEmpty(int *sizes, int seqs);
  void printSumNegative(int *data, int n);
  void printSumPositive(int *data, int n);
  void printAverage(int *data, int n);
  void printSigma(int *data, int n);
  void printDobsov(int *data, int *sizes, int seqs);
}

int main(int argc, char **argv)
{
  if (argc != 2) {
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
    delete[] sizes;
    delete[] starts;
    delete[] data;
    return 2;
  }

  if (seqs == 0) {
    delete[] sizes;
    delete[] starts;
    delete[] data;
    return 6;
  }

  if (total == 0) {
    delete[] sizes;
    delete[] starts;
    delete[] data;
    return 3;
  }

  int ok = karpovich::process(trait, data, total, sizes, seqs);
  delete[] sizes;
  delete[] starts;
  delete[] data;

  if (!ok) {
    std::cerr << "<NOT SUPPORT>\n";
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

void karpovich::printMedian(int *data, int n)
{
  int *copy = new int[n];
  for (int i = 0; i < n; ++i) {
    copy[i] = data[i];
  }
  std::sort(copy, copy + n);

  int median;
  if (n % 2 == 0) {
    median = (copy[n / 2 - 1] + copy[n / 2]) / 2;
  } else {
    median = copy[n / 2];
  }

  std::cout << median << '\n';
  delete[] copy;
}

void karpovich::printMaxln(int *sizes, int seqs)
{
  int max = 0;
  for (int i = 0; i < seqs; ++i) {
    if (sizes[i] > max) {
      max = sizes[i];
    }
  }
  std::cout << max << '\n';
}

void karpovich::printMaxseq(int *data, int *sizes, int seqs)
{
  int maxIdx = 0;
  int maxLen = 0;
  for (int i = 0; i < seqs; ++i) {
    if (sizes[i] > maxLen) {
      maxLen = sizes[i];
      maxIdx = i;
    }
  }

  std::cout << maxLen;
  if (maxLen > 0) {
    int start = 0;
    for (int i = 0; i < maxIdx; ++i) {
      start += sizes[i];
    }
    for (int i = 0; i < maxLen; ++i) {
      std::cout << " " << data[start + i];
    }
  }
  std::cout << '\n';
}

void karpovich::printMinln(int *sizes, int seqs)
{
  int min = sizes[0];
  for (int i = 1; i < seqs; ++i) {
    if (sizes[i] < min) {
      min = sizes[i];
    }
  }
  std::cout << min << '\n';
}

void karpovich::printMinseq(int *data, int *sizes, int seqs)
{
  int minIdx = 0;
  int minLen = sizes[0];
  for (int i = 1; i < seqs; ++i) {
    if (sizes[i] < minLen) {
      minLen = sizes[i];
      minIdx = i;
    }
  }

  std::cout << minLen;
  if (minLen > 0) {
    int start = 0;
    for (int i = 0; i < minIdx; ++i) {
      start += sizes[i];
    }
    for (int i = 0; i < minLen; ++i) {
      std::cout << " " << data[start + i];
    }
  }
  std::cout << '\n';
}

void karpovich::printMedianln(int *sizes, int seqs)
{
  int *copy = new int[seqs];
  for (int i = 0; i < seqs; ++i) {
    copy[i] = sizes[i];
  }
  std::sort(copy, copy + seqs);

  int median;
  if (seqs % 2 == 0) {
    median = (copy[seqs / 2 - 1] + copy[seqs / 2]) / 2;
  } else {
    median = copy[seqs / 2];
  }

  std::cout << median << '\n';
  delete[] copy;
}

void karpovich::printEmpty(int *sizes, int seqs)
{
  int cnt = 0;
  for (int i = 0; i < seqs; ++i) {
    if (sizes[i] == 0) {
      ++cnt;
    }
  }
  std::cout << cnt << '\n';
}

void karpovich::printSumNegative(int *data, int n)
{
  int sum = 0;
  for (int i = 0; i < n; ++i) {
    if (data[i] < 0) {
      sum += data[i];
    }
  }
  std::cout << sum << '\n';
}

void karpovich::printSumPositive(int *data, int n)
{
  int sum = 0;
  for (int i = 0; i < n; ++i) {
    if (data[i] > 0) {
      sum += data[i];
    }
  }
  std::cout << sum << '\n';
}

void karpovich::printAverage(int *data, int n)
{
  int sum = 0;
  for (int i = 0; i < n; ++i) {
    sum += data[i];
  }
  double avg = static_cast< double >(sum) / n;
  std::cout << avg << '\n';
}

void karpovich::printSigma(int *data, int n)
{
  int sum = 0;
  for (int i = 0; i < n; ++i) {
    sum += data[i];
  }
  double avg = static_cast< double >(sum) / n;

  double sumSq = 0.0;
  for (int i = 0; i < n; ++i) {
    double diff = data[i] - avg;
    sumSq += diff * diff;
  }

  double sigma = sqrt(sumSq / n);
  std::cout << sigma << '\n';
}

void karpovich::printDobsov(int *data, int *sizes, int seqs)
{
  int cnt = 0;
  int start = 0;
  for (int i = 0; i < seqs; ++i) {
    int sum = 0;
    for (int j = 0; j < sizes[i]; ++j) {
      sum += data[start + j];
    }
    if (sum < 61) {
      ++cnt;
    }
    start += sizes[i];
  }
  std::cout << cnt << '\n';
}

int karpovich::process(const char *trait, int *data, int total, int *sizes, int seqs)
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
  if (std::strcmp(trait, "median") == 0) {
    printMedian(data, total);
    return 1;
  }
  if (std::strcmp(trait, "maxln") == 0) {
    printMaxln(sizes, seqs);
    return 1;
  }
  if (std::strcmp(trait, "maxseq") == 0) {
    printMaxseq(data, sizes, seqs);
    return 1;
  }
  if (std::strcmp(trait, "minln") == 0) {
    printMinln(sizes, seqs);
    return 1;
  }
  if (std::strcmp(trait, "minseq") == 0) {
    printMinseq(data, sizes, seqs);
    return 1;
  }
  if (std::strcmp(trait, "medianln") == 0) {
    printMedianln(sizes, seqs);
    return 1;
  }
  if (std::strcmp(trait, "empty") == 0) {
    printEmpty(sizes, seqs);
    return 1;
  }
  if (std::strcmp(trait, "sum-negative") == 0) {
    printSumNegative(data, total);
    return 1;
  }
  if (std::strcmp(trait, "sum-positive") == 0) {
    printSumPositive(data, total);
    return 1;
  }
  if (std::strcmp(trait, "average") == 0) {
    printAverage(data, total);
    return 1;
  }
  if (std::strcmp(trait, "sigma") == 0) {
    printSigma(data, total);
    return 1;
  }
  if (std::strcmp(trait, "dobsov") == 0) {
    printDobsov(data, sizes, seqs);
    return 1;
  }
  if (std::strcmp(trait, "all") == 0) {
    printSize(total);
    printNegative(data, total);
    printPositive(data, total);
    printMedian(data, total);
    printMaxln(sizes, seqs);
    printMaxseq(data, sizes, seqs);
    printMinln(sizes, seqs);
    printMinseq(data, sizes, seqs);
    printMedianln(sizes, seqs);
    printEmpty(sizes, seqs);
    printSumNegative(data, total);
    printSumPositive(data, total);
    printAverage(data, total);
    printSigma(data, total);
    printDobsov(data, sizes, seqs);
    return 1;
  }
  return 0;
}
