#include <iostream>
#include <cstdlib>
#include <algorithm>
#include <vector>
#include <climits>

struct Sequence {
    int size;
    int* data;
};

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: ./lab trait" << std::endl;
        return 4;
    }

    std::string trait = argv[1];
    std::vector<Sequence> sequences;
    std::vector<int> all_elements;
    int max_len = 0;
    int min_len = INT_MAX;
    int empty_count = 0;

    while (std::cin) {
        int size = 0;
        if (!(std::cin >> size)) {
            break;
        }

        if (size == 0) {
            sequences.push_back({0, nullptr});
            empty_count++;
            continue;
        }

        int* arr = new int[size];
        for (int i = 0; i < size; ++i) {
            if (!(std::cin >> arr[i])) {
                std::cerr << "Error reading element" << std::endl;
                delete[] arr;
                for (auto& seq : sequences) delete[] seq.data;
                return 2;
            }
            all_elements.push_back(arr[i]);
        }

        sequences.push_back({size, arr});
        if (size > max_len) max_len = size;
        if (size < min_len) min_len = size;
    }

    if (all_elements.empty() && empty_count == 0) {
        std::cerr << "Empty input" << std::endl;
        for (auto& seq : sequences) delete[] seq.data;
        return 6;
    }

    if (all_elements.empty()) {
        std::cerr << "No elements" << std::endl;
        for (auto& seq : sequences) delete[] seq.data;
        return 3;
    }

    if (trait == "size") {
        std::cout << all_elements.size() << std::endl;
    } else if (trait == "median") {
        std::sort(all_elements.begin(), all_elements.end());
        size_t n = all_elements.size();
        if (n % 2 == 0) {
            std::cout << (all_elements[n/2 - 1] + all_elements[n/2]) / 2.0 << std::endl;
        } else {
            std::cout << all_elements[n/2] << std::endl;
        }
    } else if (trait == "maxln") {
        std::cout << max_len << std::endl;
    } else if (trait == "minln") {
        std::cout << (min_len == INT_MAX ? 0 : min_len) << std::endl;
    } else if (trait == "empty") {
        std::cout << empty_count << std::endl;
    } else if (trait == "negative") {
        int count = 0;
        for (int val : all_elements) if (val < 0) count++;
        std::cout << count << std::endl;
    } else if (trait == "positive") {
        int count = 0;
        for (int val : all_elements) if (val > 0) count++;
        std::cout << count << std::endl;
    } else if (trait == "sum-negative") {
        int sum = 0;
        for (int val : all_elements) if (val < 0) sum += val;
        std::cout << sum << std::endl;
    } else if (trait == "sum-positive") {
        int sum = 0;
        for (int val : all_elements) if (val > 0) sum += val;
        std::cout << sum << std::endl;
    } else {
        std::cout << "NOT SUPPORTED" << std::endl;
        for (auto& seq : sequences) delete[] seq.data;
        return 5;
    }

    for (auto& seq : sequences) delete[] seq.data;
    return 0;
}
