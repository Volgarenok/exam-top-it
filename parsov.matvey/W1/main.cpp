#include <iostream>
#include <string>
#include <new>

namespace parsov
{
  int run(int argc, char* argv[]);

  class SequenceBuffer
  {
  public:
    SequenceBuffer();
    ~SequenceBuffer();

    SequenceBuffer(const SequenceBuffer&) = delete;
    SequenceBuffer& operator=(const SequenceBuffer&) = delete;

    bool addValue(int value);
    size_t getCount() const;
    size_t countPositive() const;
    size_t countNegative() const;

  private:
    int* data_;
    size_t count_;
    size_t capacity_;
    bool expand();
  };
}

parsov::SequenceBuffer::SequenceBuffer()
  : data_(nullptr)
  , count_(0)
  , capacity_(0)
{
}

parsov::SequenceBuffer::~SequenceBuffer()
{
  delete[] data_;
}

bool parsov::SequenceBuffer::addValue(int value)
{
  if (count_ >= capacity_)
  {
    if (!expand())
    {
      return false;
    }
  }
  if (data_)
  {
    data_[count_++] = value;
    return true;
  }
  return false;
}

size_t parsov::SequenceBuffer::getCount() const
{
  return count_;
}

size_t parsov::SequenceBuffer::countPositive() const
{
  size_t result = 0;
  for (size_t i = 0; i < count_; ++i)
  {
    if (data_[i] > 0)
    {
      result++;
    }
  }
  return result;
}

size_t parsov::SequenceBuffer::countNegative() const
{
  size_t result = 0;
  for (size_t i = 0; i < count_; ++i)
  {
    if (data_[i] < 0)
    {
      result++;
    }
  }
  return result;
}

bool parsov::SequenceBuffer::expand()
{
  const size_t new_capacity = (capacity_ == 0) ? 10 : capacity_ * 2;
  int* new_data = new(std::nothrow) int[new_capacity];
  
  if (!new_data)
  {
    return false;
  }

  for (size_t i = 0; i < count_; ++i)
  {
    new_data[i] = data_[i];
  }

  delete[] data_;
  data_ = new_data;
  capacity_ = new_capacity;
  return true;
}

int main(int argc, char* argv[])
{
  return parsov::run(argc, argv);
}

int parsov::run(int argc, char* argv[])
{
  if (argc != 2)
  {
    return 4;
  }

  const std::string trait = argv[1];
  parsov::SequenceBuffer storage;
  
  int n = 0;
  bool has_any_input = false;

  while (std::cin >> n)
  {
    has_any_input = true;
    if (n < 0)
    {
      return 2;
    }

    for (int i = 0; i < n; ++i)
    {
      int value = 0;
      if (!(std::cin >> value))
      {
        return 7;
      }
      if (!storage.addValue(value))
      {
        return 1;
      }
    }
  }

  if (!has_any_input)
  {
    if (std::cin.eof())
    {
      return 6;
    }
    return 2;
  }

  if (storage.getCount() == 0)
  {
    return 3;
  }

  if (trait == "size")
  {
    std::cout << storage.getCount() << "\n";
  }
  else if (trait == "positive")
  {
    std::cout << storage.countPositive() << "\n";
  }
  else if (trait == "negative")
  {
    std::cout << storage.countNegative() << "\n";
  }
  else
  {
    std::cout << "<NOT SUPPORT>\n";
    return 5;
  }

  return 0;
}
