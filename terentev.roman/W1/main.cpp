#include <iostream>
#include <fstream>
#include <string>

namespace terentev {

void die(int code, const char* msg) {
  std::cerr << msg << "\n";
  std::exit(code);
}

struct Sequence {
  long long* a = nullptr;
  std::size_t n = 0;

  ~Sequence() {
    delete[] a;
  }

  Sequence() = default;
  Sequence(const Sequence&) = delete;
  Sequence& operator=(const Sequence&) = delete;

  Sequence(Sequence&& other) noexcept {
    a = other.a;
    n = other.n;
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
};

struct SeqArray {
  Sequence* data = nullptr;
  std::size_t sz = 0;
  std::size_t cap = 0;

  ~SeqArray() { 
    delete[] data;
  }

  void reserve(std::size_t newCap) {
    if (newCap <= cap) {
      return;
    }
    Sequence* nd = new (std::nothrow) Sequence[newCap];
    if (!nd) {
      die(1, "Memory allocation failed");
    }
    for (std::size_t i = 0; i < sz; ++i) {
      nd[i] = static_cast<Sequence&&>(data[i]);
    }
    delete[] data;
    data = nd;
    cap = newCap;
  }

  void push_back(Sequence&& v) {
    if (sz == cap) {
      reserve(cap ? cap * 2 : 8);
    }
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
  for (const char* s : sup){
    if (t == s){
      return true;
    }
  return false;
  }
}

bool readLL(std::istream& in, long long& x) {
  if (in >> x) {
    return true;
  }
  return false;
}

bool readOneFile(const char* filename, SeqArray& seqs, std::ofstream& out, bool& fileHadAnyToken, bool& fileHadAnyElement) {
  std::ifstream in(filename);
  if (!in.is_open()) {
    return false;
  }

  fileHadAnyToken = false;
  fileHadAnyElement = false;

  while (true) {
    long long nll;
    if (!readLL(in, nll)) {
      if (in.eof()) {
        break;
      }
      die(2, "Failed to parse number");
    }
    fileHadAnyToken = true;

    if (nll < 0) die(2, "Failed to parse number");
    std::size_t n = (std::size_t)nll;

    Sequence s;
    s.n = n;
    if (n > 0) {
      s.a = new (std::nothrow) long long[n];
      if (!s.a) {
        die(1, "Memory allocation failed");
      }
    }

    for (std::size_t i = 0; i < n; ++i) {
      long long x;
      if (!readLL(in, x)) {
        if (in.eof()) {
          die(13, "Input ended early");
        }
        die(2, "Failed to parse number");
      }
      s.a[i] = x;
    }

    if (n > 0) fileHadAnyElement = true;

    out << s.n;
    for (std::size_t i = 0; i < s.n; ++i) {
      out << " " << s.a[i];
    }
    out << "\n";
    seqs.push_back(static_cast<Sequence&&>(s));
  }
  return true;
}

int main(int argc, char* argv[]) {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  if (argc < 4) {
    terentev::die(4, "Incorrect command line arguments");
  }
  std::string trait = argv[1];
  const char* outName = argv[2];

  if (!terentev::traitInList(trait)) {
    terentev::die(5, "Trait is not in the list");
  }
  std::ofstream out(outName);
  if (!out.is_open()) {
    terentev::die(11, "Failed to open output file");
  }
  terentev::SeqArray seqs;

  bool anyOpenFail = false;
  bool anyFileHadAnyToken = false;
  bool anyElementOverall = false;

  for (int i = 3; i < argc; ++i) {
    bool fileHadAnyToken = false;
    bool fileHadAnyElement = false;

    bool ok = terentev::readOneFile(argv[i], seqs, out, fileHadAnyToken, fileHadAnyElement);
    if (!ok) {
      anyOpenFail = true;
      continue;
    }

    if (fileHadAnyToken) {
      anyFileHadAnyToken = true;
    }
    if (fileHadAnyElement) {
      anyElementOverall = true;
    }
  }

  if (anyOpenFail) {
    terentev::die(11, "At least one file could not be opened");
  }
  if (!anyFileHadAnyToken) {
    terentev::die(12, "All input files are empty");
  }
  if (!anyElementOverall) {
    terentev::die(3, "No elements");
  }
  std::size_t totalSize = 0;
  std::size_t maxLen = 0;
  std::size_t minLen = std::numeric_limits<std::size_t>::max();

  for (std::size_t i = 0; i < seqs.sz; ++i) {
    const terentev::Sequence& s = seqs[i];
    totalSize += s.n;
    if (s.n > maxLen) {
      maxLen = s.n;
    }
    if (s.n < minLen) {
      minLen = s.n;
    }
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
