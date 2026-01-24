#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: ./lab trait" << std::endl;
        return 4;
    }

    std::string trait = argv[1];
    std::vector<std::vector<int>> sequences;
    std::vector<int> all_elements;
    int total_elements = 0;
    int empty_count = 0;
    int max_len = 0;
    int min_len = 0;
    bool first_seq = true;

    while (std::cin) {
        int size = 0;
        if (!(std::cin >> size)) {
            break;
        }

        if (size == 0) {
            empty_count++;
            sequences.push_back({});
            continue;
        }

        std::vector<int> seq;
        for (int i = 0; i < size; ++i) {
            int value = 0;
            if (!(std::cin >> value)) {
                std::cerr << "Error reading element" << std::endl;
                return 2;
            }
            seq.push_back(value);
            all_elements.push_back(value);
            total_elements++;
        }

        sequences.push_back(seq);
        if (first_seq || size > max_len) {
            max_len = size;
        }
        if (first_seq || size < min_len) {
            min_len = size;
        }
        first_seq = false;
    }

    if (total_elements == 0 && empty_count == 0) {
        std::cerr << "Empty input" << std::endl;
        return 6;
    }

    if (total_elements == 0) {
        std::cerr << "No elements" << std::endl;
        return 3;
    }

    if (trait == "size") {
        std::cout << total_elements << std::endl;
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
        std::cout << min_len << std::endl;
    } else if (trait == "empty") {
        std::cout << empty_count << std::endl;
    } else if (trait == "negative") {
        int count = 0;
        for (int val : all_elements) {
            if (val < 0) {
                count++;
            }
        }
        std::cout << count << std::endl;
    } else if (trait == "positive") {
        int count = 0;
        for (int val : all_elements) {
            if (val > 0) {
                count++;
            }
        }
        std::cout << count << std::endl;
    } else if (trait == "sum-negative") {
        int sum = 0;
        for (int val : all_elements) {
            if (val < 0) {
                sum += val;
            }
        }
        std::cout << sum << std::endl;
    } else if (trait == "sum-positive") {
        int sum = 0;
        for (int val : all_elements) {
            if (val > 0) {
                sum += val;
            }
        }
        std::cout << sum << std::endl;
    } else if (trait == "average") {
        double sum = 0;
        for (int val : all_elements) {
            sum += val;
        }
        std::cout << sum / all_elements.size() << std::endl;
    } else if (trait == "dobsov") {
        std::cout << sequences.size() << std::endl;
    } else {
        std::cout << "NOT SUPPORTED" << std::endl;
        return 5;
    }

    return 0;
}
