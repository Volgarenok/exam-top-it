#include <iostream>
#include <vector>

class Sequence {
private:
  std::vector<int> elements;

public:
  Sequence() = default;

  void addElement(int value)
  {
    elements.push_back(value);
  }

  size_t size() const
  {
      return elements.size();
  }

  bool empty() const
  {
      return elements.empty();
  }

  int operator[](size_t index) const
  {
      return elements[index];
  }
};

int main(int argc, char *argv[])
{

}