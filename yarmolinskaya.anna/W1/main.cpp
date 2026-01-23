#include <iostream>
#include <new>
#include <cstring>

using namespace yarmolinskaya {
int fail(int code, const char* msg) {
    std::cerr << msg << "\n";
    return code;
}

void free_all(int** sequences, int* lengths, int seq_count) {
    if (sequences) {
        for (int i = 0; i < seq_count; ++i) {
            delete[] sequences[i];
        }
    }
    delete[] sequences;
    delete[] lengths;
}

int main(int argc, char* argv[]) {
  if (argc != 2) {
    return yarmolinskaya::report(4, "Invalid command line arguments");
}

  const char* trait = argv[1];

  bool is_size     = std::strcmp(trait, "size") == 0;
  bool is_positive = std::strcmp(trait, "positive") == 0;
  bool is_negative = std::strcmp(trait, "negative") == 0;
  bool is_empty    = std::strcmp(trait, "empty") == 0;
  bool is_all      = std::strcmp(trait, "all") == 0;

  if (!(is_size || is_positive || is_negative || is_empty || is_all)) {
   std::cout << "<NOT SUPPORT>\n";
   return 0;
}

int capacity = 8;
  int seq_count = 0;

  int** sequences = new (std::nothrow) int*[capacity];
  int* lengths    = new (std::nothrow) int[capacity];

  if (!sequences || !lengths) {
   free_all(sequences, lengths, seq_count);
   return yarmolinskaya::report(1, "Memory allocation failed");
}

  bool any_input = false;

  while (true) {
  int len;
  if (!(std::cin >> len)) {
  if (std::cin.eof()) break;
  free_all(sequences, lengths, seq_count);
  return yarmolinskaya::report(2, "Failed to read sequence length");
}
  any_input = true;

  if (len < 0) {
   free_all(sequences, lengths, seq_count);
   return yarmolinskaya::report(2, "Negative sequence length");
  }

if (seq_count == capacity) {
   capacity *= 2;
   int** new_seq = new (std::nothrow) int*[capacity];
   int* new_len  = new (std::nothrow) int[capacity];
   if (!new_seq || !new_len) {
    delete[] new_seq;
    delete[] new_len;
    free_all(sequences, lengths, seq_count);
    return yarmolinskaya::report(1, "Memory allocation failed");
   }
   for (int i = 0; i < seq_count; ++i) {
    new_seq[i] = sequences[i];
    new_len[i] = lengths[i];
   }

   delete[] sequences;
   delete[] lengths;
   sequences = new_seq;
   lengths = new_len;
  }


  lengths[seq_count] = len;

  if (len > 0) {
   sequences[seq_count] = new (std::nothrow) int[len];
   if (!sequences[seq_count]) {
    free_all(sequences, lengths, seq_count);
    return yarmolinskaya::report(1, "Memory allocation failed");
   }

   for (int i = 0; i < len; ++i) {
    if (!(std::cin >> sequences[seq_count][i])) {
     if (std::cin.eof()) {
      free_all(sequences, lengths, seq_count + 1);
      return yarmolinskaya::report(7, "Not enough elements in sequence");
     }
     free_all(sequences, lengths, seq_count + 1);
     return yarmolinskaya::report(2, "Failed to read sequence element");
    }
     }
        } else {
           sequences[seq_count] = nullptr;
        }

        seq_count++;
  }

  if (!any_input) {
   free_all(sequences, lengths, seq_count);
   return yarmolinskaya::report(6, "Empty input");
  }
  if (!any_input) {
   free_all(sequences, lengths, seq_count);
   return yarmolinskaya::report(6, "Empty input");
  }
  int total_size = 0;
  int positive = 0;
  int negative = 0;
  int empty = 0;

  for (int i = 0; i < seq_count; ++i) {
   if (lengths[i] == 0) {
    empty++;
    continue;
   }

   for (int j = 0; j < lengths[i]; ++j) {
    total_size++;
    if (sequences[i][j] > 0) positive++;
    if (sequences[i][j] < 0) negative++;
   }
  }

  if (total_size == 0) {
   free_all(sequences, lengths, seq_count);
   return yarmolinskaya::report(3, "No elements in all sequences");
  }

  if (is_size || is_all) {
   std::cout << total_size << "\n";
  }
  if (is_positive || is_all) {
   std::cout << positive << "\n";
  }
  if (is_negative || is_all) {
   std::cout << negative << "\n";
  }
  if (is_empty || is_all) {
   std::cout << empty << "\n";
  }

  free_all(sequences, lengths, seq_count);
  return 0;
}
