#include <iostream>

namespace kuznetsov {
  void append(int*** array, int** element, size_t capacity);
  void append(size_t** array, size_t element, size_t capacity);
  void deleting(int** array, size_t count);
  int match(const char* const* commands, const char* enter, size_t count);

  void size(int*** seqs, size_t** lens, size_t count);
  void median(int*** seqs, size_t** lens, size_t count);
  void maxln(int*** seqs, size_t** lens, size_t count);
  void maxseq(int*** seqs, size_t** lens, size_t count);
  void minln(int*** seqs, size_t** lens, size_t count);
  void minseq(int*** seqs, size_t** lens, size_t count);
  void negative(int*** seqs, size_t** lens, size_t count);
  void positive(int*** seqs, size_t** lens, size_t count);
  void medianln(int*** seqs, size_t** lens, size_t count);
  void empty(int*** seqs, size_t** lens, size_t count);
  void sumNegative(int*** seqs, size_t** lens, size_t count);
  void sumPositive(int*** seqs, size_t** lens, size_t count);
  void average(int*** seqs, size_t** lens, size_t count);
  void sigma(int*** seqs, size_t** lens, size_t count);
  void dobsov(int*** seqs, size_t** lens, size_t count);

  int compareInt(const void* a, const void* b);

}

int main(int argc, char* args[])
{
  using processFunc = void(*)(int***, size_t**, size_t);
  size_t countCommands = 16;
  char* parametrs[] = {
        "size", "median", "maxln", "maxseq", "minln", "minseq", "negative", "positive", "medianln",
        "empty", "sum-negative", "sum-positive", "average", "sigma", "dobsov", "all"
      };
  namespace kuz = kuznetsov;
  processFunc funcs[]{
        kuz::size, kuz::median, kuz::maxln, kuz::maxseq, kuz::minln, kuz::minseq,
        kuz::negative, kuz::positive, kuz::medianln, kuz::empty, kuz::sumNegative,
        kuz::sumPositive, kuz::average, kuz::sigma, kuz::dobsov
      };

  int matched = kuznetsov::match(parametrs, args[1], countCommands);
  if (argc != 2 || matched == -1) {
    return 4;
  }

  int** sequences = nullptr;
  size_t* lensOfSeq = nullptr;
  size_t count = 0;
  do {
    size_t len = 0;
    std::cin >> len;
    if (std::cin.fail()) {
      return 2;
    }
    int* array = nullptr;
    try {
      array = new int[len];
    } catch (const std::bad_alloc&) {
      return 1;
    }
    size_t i = 0;
    for (; i < len && !std::cin.eof(); i++) {
      std::cin >> array[i];
    }
    if (i == len) {
      try {
        kuznetsov::append(&sequences, &array, count);
        kuznetsov::append(&lensOfSeq, len, count);
        count++;
      } catch (const std::bad_alloc&) {
        delete[] array;
        kuznetsov::deleting(sequences, count);
        delete[] lensOfSeq;
      }
      continue;
    }
    if (std::cin.fail() && !std::cin.eof()) {
      delete[] array;
      return 2;
    }
    if (i < len) {
      delete[] array;
      return 7;
    }
  } while (!std::cin.eof());

  if ()

}

void kuznetsov::append(int*** array, int** element, size_t capacity)
{
  int** newSeq = new int*[capacity + 1];
  for (size_t i = 0; i < capacity; ++i) {
    newSeq[i] = (*array)[i];
  }
  newSeq[capacity] = *element;
  delete[] *array;
  *array = newSeq;
}

void kuznetsov::deleting(int** array, size_t count)
{
  for (size_t i = 0; i < count; ++i) {
    delete[] array[i];
  }
  delete[] array;
}

int kuznetsov::match(const char* const* commands, const char* enter, size_t count)
{
  for (int i = 0; i < count; ++i) {
    if (std::strcmp(commands[i], enter) == 0) {
      return i;
    }
  }
  return -1;
}

void kuznetsov::append(size_t** array, size_t element, size_t capacity)
{
  size_t* newArr = new size_t[capacity + 1];
  for (size_t i = 0; i < capacity; ++i) {
    newArr[i] = (*array)[i];
  }
  newArr[capacity] = element;
  delete[] *array;
  *array = newArr;
}

void kuznetsov::size(int*** seqs, size_t** lens, size_t count)
{
  size_t total = 0;
  for (size_t i = 0; i < count; ++i) {
    total += (*lens)[i];
  }
  std::cout << total << '\n';
}

void kuznetsov::median(int*** seqs, size_t** lens, size_t count)
{
  size_t total = 0;
  for (size_t i = 0; i < count; ++i) {
    total += (*lens)[i];
  }
  if (total == 0) {
    std::cout << "undefined" << '\n';
    return;
  }

  int* all = new int[total];
  size_t idx = 0;
  for (size_t i = 0; i < count; ++i) {
    for (size_t j = 0; j < (*lens)[i]; ++j) {
      all[idx++] = (*seqs)[i][j];
    }
  }

  std::qsort(all, total, sizeof(int), kuznetsov::compareInt);

  if (total % 2 == 1) {
    std::cout << all[total / 2] << '\n';
  } else {
    std::cout << (all[total / 2 - 1] + all[total / 2]) / 2 << '\n';
  }

  delete[] all;
}

void kuznetsov::maxln(int*** seqs, size_t** lens, size_t count)
{
  if (count == 0) {
    std::cout << 0 << '\n';
    return;
  }
  size_t max_len = (*lens)[0];
  for (size_t i = 1; i < count; ++i) {
    if ((*lens)[i] > max_len) {
      max_len = (*lens)[i];
    }
  }
  std::cout << max_len << '\n';
}

void kuznetsov::maxseq(int*** seqs, size_t** lens, size_t count)
{
  if (count == 0) {
    std::cout << 0 << '\n';
    return;
  }
  size_t idx = 0;
  for (size_t i = 1; i < count; ++i) {
    if ((*lens)[i] > (*lens)[idx]) {
      idx = i;
    }
  }
  std::cout << (*lens)[idx];
  for (size_t j = 0; j < (*lens)[idx]; ++j) {
    std::cout << " " << (*seqs)[idx][j];
  }
  std::cout << '\n';
}

void kuznetsov::minln(int*** seqs, size_t** lens, size_t count)
{
  if (count == 0) {
    std::cout << 0 << '\n';
    return;
  }
  size_t min_len = (*lens)[0];
  for (size_t i = 1; i < count; ++i) {
    if ((*lens)[i] < min_len) {
      min_len = (*lens)[i];
    }
  }
  std::cout << min_len << '\n';
}

void kuznetsov::minseq(int*** seqs, size_t** lens, size_t count)
{
  if (count == 0) {
    std::cout << 0 << '\n';
    return;
  }
  size_t idx = 0;
  for (size_t i = 1; i < count; ++i) {
    if ((*lens)[i] < (*lens)[idx]) {
      idx = i;
    }
  }
  std::cout << (*lens)[idx];
  for (size_t j = 0; j < (*lens)[idx]; ++j) {
    std::cout << " " << (*seqs)[idx][j];
  }
  std::cout << '\n';
}

void kuznetsov::negative(int*** seqs, size_t** lens, size_t count)
{
  size_t cnt = 0;
  for (size_t i = 0; i < count; ++i) {
    for (size_t j = 0; j < (*lens)[i]; ++j) {
      if ((*seqs)[i][j] < 0) {
        ++cnt;
      }
    }
  }
  std::cout << cnt << '\n';
}

void kuznetsov::positive(int*** seqs, size_t** lens, size_t count)
{
  size_t cnt = 0;
  for (size_t i = 0; i < count; ++i) {
    for (size_t j = 0; j < (*lens)[i]; ++j) {
      if ((*seqs)[i][j] > 0) {
        ++cnt;
      }
    }
  }
  std::cout << cnt << '\n';
}

void kuznetsov::medianln(int*** seqs, size_t** lens, size_t count)
{
  if (count == 0) {
    std::cout << 0 << '\n';
    return;
  }
  size_t* lengths = new size_t[count];
  for (size_t i = 0; i < count; ++i) {
    lengths[i] = (*lens)[i];
  }


  if (count % 2 == 1) {
    std::cout << lengths[count / 2] << '\n';
  } else {
    std::cout << (lengths[count / 2 - 1] + lengths[count / 2]) / 2 << '\n';
  }

  delete[] lengths;
}

void kuznetsov::empty(int*** seqs, size_t** lens, size_t count)
{
  size_t cnt = 0;
  for (size_t i = 0; i < count; ++i) {
    if ((*lens)[i] == 0) {
      ++cnt;
    }
  }
  std::cout << cnt << '\n';
}

void kuznetsov::sumNegative(int*** seqs, size_t** lens, size_t count)
{
  long long sum = 0;
  for (size_t i = 0; i < count; ++i) {
    for (size_t j = 0; j < (*lens)[i]; ++j) {
      if ((*seqs)[i][j] < 0) {
        sum += (*seqs)[i][j];
      }
    }
  }
  std::cout << sum << '\n';
}

void kuznetsov::sumPositive(int*** seqs, size_t** lens, size_t count)
{
  long long sum = 0;
  for (size_t i = 0; i < count; ++i) {
    for (size_t j = 0; j < (*lens)[i]; ++j) {
      if ((*seqs)[i][j] > 0) {
        sum += (*seqs)[i][j];
      }
    }
  }
  std::cout << sum << '\n';
}

void kuznetsov::average(int*** seqs, size_t** lens, size_t count)
{
  long long total = 0;
  size_t total_count = 0;
  for (size_t i = 0; i < count; ++i) {
    for (size_t j = 0; j < (*lens)[i]; ++j) {
      total += (*seqs)[i][j];
      ++total_count;
    }
  }
  if (total_count == 0) {
    std::cout << "undefined" << '\n';
    return;
  }
  std::cout << total / static_cast<long long>(total_count) << '\n';
}

void kuznetsov::sigma(int*** seqs, size_t** lens, size_t count)
{
  size_t total = 0;
  for (size_t i = 0; i < count; ++i) {
    total += (*lens)[i];
  }
  if (total == 0) {
    std::cout << 0 << '\n';
    return;
  }

  int* all = new int[total];
  size_t idx = 0;
  for (size_t i = 0; i < count; ++i) {
    for (size_t j = 0; j < (*lens)[i]; ++j) {
      all[idx++] = (*seqs)[i][j];
    }
  }

  double mean = 0.0;
  for (size_t i = 0; i < total; ++i) {
    mean += all[i];
  }
  mean /= total;


  double variance = 0.0;
  for (size_t i = 0; i < total; ++i) {
    double diff = all[i] - mean;
    variance += diff * diff;
  }
  variance /= total;

  double stddev = std::sqrt(variance);
  std::cout << static_cast<long long>(std::round(stddev)) << '\n';

  delete[] all;
}

void kuznetsov::dobsov(int*** seqs, size_t** lens, size_t count)
{
  size_t cnt = 0;
  for (size_t i = 0; i < count; ++i) {
    long long sum = 0;
    for (size_t j = 0; j < (*lens)[i]; ++j) {
      sum += (*seqs)[i][j];
    }
    if (sum < 61) {
      ++cnt;
    }
  }
  std::cout << cnt << '\n';
}
int kuznetsov::compareInt(const void* a, const void* b)
{
  int ia = *static_cast<const int*>(a);
  int ib = *static_cast<const int*>(b);
  return (ia > ib) - (ia < ib);
}


