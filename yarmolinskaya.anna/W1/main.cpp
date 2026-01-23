#include <iostream>
#include <new>
#include <cstring>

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
