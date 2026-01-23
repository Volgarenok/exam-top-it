#include <iostream>
#include <string>

namespace parsov {
int run(int argc, char *argv[]);

class SequenceBuffer {
public:
  SequenceBuffer();
  ~SequenceBuffer();

  SequenceBuffer(const SequenceBuffer &) = delete;
  SequenceBuffer &operator=(const SequenceBuffer &) = delete;

  bool addValue(int value);
  size_t getCount() const;

private:
  int *data_;
  size_t count_;
  size_t capacity_;
  bool expand();
};
} // namespace parsov

parsov::SequenceBuffer::SequenceBuffer()
    : data_(nullptr), count_(0), capacity_(0) {}

parsov::SequenceBuffer::~SequenceBuffer() { delete[] data_; }

bool parsov::SequenceBuffer::addValue(int value) {
  if (count_ >= capacity_) {
    if (!expand()) {
      return false;
    }
  }
  data_[count_++] = value;
  return true;
}

size_t parsov::SequenceBuffer::getCount() const { return count_; }

bool parsov::SequenceBuffer::expand() {
  const size_t new_capacity = (capacity_ == 0) ? 10 : capacity_ * 2;
  int *new_data = new (std::nothrow) int[new_capacity];

  if (!new_data) {
    return false;
  }

  for (size_t i = 0; i < count_; ++i) {
    new_data[i] = data_[i];
  }

  delete[] data_;
  data_ = new_data;
  capacity_ = new_capacity;
  return true;
}

int main(int argc, char *argv[]) { return parsov::run(argc, argv); }

int parsov::run(int argc, char *argv[]) {
  if (argc != 2) {
    return 4;
  }

  const std::string trait = argv[1];

  if (trait != "size") {
    std::cout << "<NOT SUPPORT>" << std::endl;
    return 5;
  }

  return 0;
}
