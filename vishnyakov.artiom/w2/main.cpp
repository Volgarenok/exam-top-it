#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <sstream>


class Sequence
{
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

  const std::vector<int>& getElements() const
  {
    return elements;
  }

  std::string toString() const
  {
    std::ostringstream oss;
    if (!elements.empty())
    {
      oss << elements[0];
      for (size_t i = 1; i < elements.size(); ++i)
      {
        oss << " " << elements[i];
      }
    }
    return oss.str();
  }
};

int main()
{}
