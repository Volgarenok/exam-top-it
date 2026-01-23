#include <iostream>
#include <string>

namespace terentev {
  void die(int code, const char* msg) {
    std::cerr << msg << "\n";
    std::exit(code);
  }

  bool readLL(long long& x) {
    return (std::cin >> x) ? true : false;
  }

  struct Sequence {
    long long* a = nullptr;
    std::size_t n = 0;

    Sequence() = default;
    Sequence(const Sequence&) = delete;
    Sequence& operator=(const Sequence&) = delete;

    Sequence(Sequence&& other) noexcept : a(other.a), n(other.n) {
      other.a = nullptr;
      other.n = 0;
    }

    Sequence& operator=(Sequence&& other) noexcept {
      if (this != &other) {
        delete[] a;
        a = other.a;
        n = other.n;
        other.a = nullptr;
        other.n = 0;
      }
      return *this;
    }

    ~Sequence() {
      delete[] a;
    }
  };

  struct SeqArray {
    Sequence* data = nullptr;
    std::size_t sz = 0;
    std::size_t cap = 0;

    SeqArray() = default;
    SeqArray(const SeqArray&) = delete;
    SeqArray& operator=(const SeqArray&) = delete;

    ~SeqArray() {
      delete[] data;
    }

    void reserve(std::size_t newCap) {
      if (newCap <= cap) return;
      Sequence* nd = new (std::nothrow) Sequence[newCap];
      if (!nd) die(1, "Memory allocation failed");

      for (std::size_t i = 0; i < sz; ++i) {
        nd[i] = static_cast<Sequence&&>(data[i]);
      }
      delete[] data;
      data = nd;
      cap = newCap;
    }

    void push_back(Sequence&& v) {
      if (sz == cap) reserve(cap ? cap * 2 : 8);
      data[sz++] = static_cast<Sequence&&>(v);
    }

    Sequence& operator[](std::size_t i) {
      return data[i];
    }
    const Sequence& operator[](std::size_t i) const {
      return data[i];
    }
  };

  bool traitInList(const std::string& t) {
    static const char* sup[] = {
      "size","median","maxln","maxseq","minln","minseq","negative","positive",
      "medianln","empty","sum-negative","sum-positive","average","sigma","dobsov","all"
    };
    for (const char* s : sup) {
      if (t == s) return true;
    }
    return false;
  }
}
int main(int argc, char* argv[]) {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  if (argc != 2) {
    terentev::die(4, "Incorrect command line arguments");
  }
  std::string trait = argv[1];
  if (!terentev::traitInList(trait)){
    terentev::die(5, "Trait is not in the list");
  }
  terentev::SeqArray seqs;

  bool sawAnyToken = false;
  while (true) {
    long long nll;
    if (!terentev::readLL(nll)) {
      if (std::cin.eof()) {
        break;
      }
      terentev::die(2, "Failed to parse number");
    }

    sawAnyToken = true;
    if (nll < 0) terentev::die(2, "Failed to parse number");

    std::size_t n = static_cast<std::size_t>(nll);

    terentev::Sequence s;
    s.n = n;

    if (n > 0) {
      s.a = new (std::nothrow) long long[n];
      if (!s.a){
        terentev::die(1, "Memory allocation failed");
      }
    }

    for (std::size_t i = 0; i < n; ++i) {
      long long x;
      if (!terentev::readLL(x)) {
        if (std::cin.eof()) {
          terentev::die(7, "Input ended early");
        }
        terentev::die(2, "Failed to parse number");
      }
      s.a[i] = x;
    }

    seqs.push_back(static_cast<terentev::Sequence&&>(s));
  }

  if (!sawAnyToken) terentev::die(6, "Empty input");

  bool hasAnyElement = false;
  std::size_t totalSize = 0;
  std::size_t maxLen = 0;
  std::size_t minLen = std::numeric_limits<std::size_t>::max();

  for (std::size_t i = 0; i < seqs.sz; ++i) {
    const terentev::Sequence& s = seqs[i];
    totalSize += s.n;
    if (s.n > 0) {
      hasAnyElement = true;
    }
    if (s.n > maxLen) {
      maxLen = s.n;
    }
    if (s.n < minLen) {
      minLen = s.n;
    }
  }
  if (!hasAnyElement) {
    terentev::die(3, "No elements");
  }
  if (trait == "size") {
    std::cout << totalSize << "\n";
  } else if (trait == "maxln") {
    std::cout << maxLen << "\n";
  } else if (trait == "minln") {
    std::cout << minLen << "\n";
  } else {
    std::cout << "NOT SUPPORT\n";
  }
}
