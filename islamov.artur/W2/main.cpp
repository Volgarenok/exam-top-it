#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>

int main(int argc, char* argv[]) {
  if (argc < 4) {
    std::cerr << "Error: need at least 3 arguments" << std::endl;
    return 4;
  }
  std::string tr = argv[1];
  if (tr != "size" && tr != "maxln" && tr != "minln" && tr != "positive" && tr != "negative" && tr != "average") {
    std::cerr << "<NOT SUPPORTED>" << std::endl;
    std::ofstream out(argv[2]);
    if (out) out.close();
    return 5;
  }
  std::ofstream out_f(argv[2]);
  if (!out_f) {
    std::cerr << "Error: cannot open output file" << std::endl;
    return 11;
  }
  long tot = 0;
  long max_len = 0;
  long min_len = std::numeric_limits< long >::max();
  long pos_cnt = 0;
  long neg_cnt = 0;
  long long sum_all = 0;
  bool has_el = false;
  bool file_err = false;
  bool empty_file = false;
  bool incomplete = false;
  for (int i = 3; i < argc; ++i) {
    std::ifstream in(argv[i]);
    if (!in) {
      std::cerr << "Error: cannot open input file" << std::endl;
      file_err = true;
      continue;
    }
    bool file_has_any = false;
    while (true) {
      long n = 0;
      if (not (in >> n)) {
        if (in.eof()) {
          break;
        }
        std::cerr << "Error: failed to parse number" << std::endl;
        file_err = true;
        break;
      }
      file_has_any = true;
      if (n < 0) {
        std::cerr << "Error: failed to parse number" << std::endl;
        file_err = true;
        break;
      }
      if (n > max_len) {
        max_len = n;
      }
      if (n < min_len) {
        min_len = n;
      }
      std::vector< long > seq;
      for (long j = 0; j < n; ++j) {
        long val = 0;
        if (not (in >> val)) {
          if (in.eof()) {
            std::cerr << "Error: insufficient elements in sequence" << std::endl;
            incomplete = true;
            file_err = true;
          } else {
            std::cerr << "Error: failed to parse number" << std::endl;
            file_err = true;
          }
          break;
        }
        seq.push_back(val);
        sum_all += val;
        if (val > 0) {
          ++pos_cnt;
        } else if (val < 0) {
          ++neg_cnt;
        }
      }
      if (file_err) break;
      tot += n;
      if (n > 0) has_el = true;
      for (size_t k = 0; k < seq.size(); ++k) {
        if (k > 0) out_f << " ";
        out_f << seq[k];
      }
      out_f << "\n";
    }
    in.close();
    if (!file_has_any && !file_err) {
      empty_file = true;
    }
    if (file_err) break;
  }
  out_f.close();
  if (min_len == std::numeric_limits< long >::max()) {
    min_len = 0;
  }
  if (file_err) {
    if (incomplete) return 13;
    if (empty_file) return 12;
    return 2;
  }
  if (!has_el) {
    std::cerr << "Error: no elements found" << std::endl;
    return 3;
  }
  if (tr == "size") {
    std::cout << tot << std::endl;
  } else if (tr == "maxln") {
    std::cout << max_len << std::endl;
  } else if (tr == "minln") {
    std::cout << min_len << std::endl;
  } else if (tr == "positive") {
    std::cout << pos_cnt << std::endl;
  } else if (tr == "negative") {
    std::cout << neg_cnt << std::endl;
  } else if (tr == "average") {
    double avg = static_cast< double >(sum_all) / tot;
    std::cout << avg << std::endl;
  }
  return 0;
}
