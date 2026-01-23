#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cerr << "Usage: ./lab trait output input1 input2 ..." << std::endl;
        return 4;
    }

    std::string trait = argv[1];
    std::string output_file = argv[2];
    std::vector<std::string> input_files;
    for (int i = 3; i < argc; ++i) {
        input_files.push_back(argv[i]);
    }

    std::ofstream out(output_file);
    if (!out.is_open()) {
        std::cerr << "Cannot open output file" << std::endl;
        return 11;
    }

    std::vector<int> all_elements;
    int empty_count = 0;
    int max_len = 0;
    int min_len = 0;
    bool first = true;

    for (const auto& file_name : input_files) {
        std::ifstream in(file_name);
        if (!in.is_open()) {
            std::cerr << "Cannot open input file: " << file_name << std::endl;
            return 11;
        }

        while (in) {
            int size = 0;
            if (!(in >> size)) {
                break;
            }

            if (size == 0) {
                out << std::endl;
                empty_count++;
                continue;
            }

            std::vector<int> seq;
            for (int i = 0; i < size; ++i) {
                int value = 0;
                if (!(in >> value)) {
                    std::cerr << "Error reading element" << std::endl;
                    return 13;
                }
                seq.push_back(value);
                all_elements.push_back(value);
            }

            if (first || seq.size() > max_len) {
                max_len = seq.size();
            }
            if (first || seq.size() < min_len) {
                min_len = seq.size();
            }
            first = false;

            out << seq.size();
            for (int val : seq) {
                out << " " << val;
            }
            out << std::endl;
        }
        in.close();
    }

    out.close();

    if (all_elements.empty()) {
        std::cerr << "No elements" << std::endl;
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
        std::cout << min_len << std::endl;
    } else if (trait == "empty") {
        std::cout << empty_count << std::endl;
    } else if (trait == "negative") {
        int count = 0;
        for (int val : all_elements) {
            if (val < 0) count++;
        }
        std::cout << count << std::endl;
    } else if (trait == "positive") {
        int count = 0;
        for (int val : all_elements) {
            if (val > 0) count++;
        }
        std::cout << count << std::endl;
    } else if (trait == "sum-negative") {
        int sum = 0;
        for (int val : all_elements) {
            if (val < 0) sum += val;
        }
        std::cout << sum << std::endl;
    } else if (trait == "sum-positive") {
        int sum = 0;
        for (int val : all_elements) {
            if (val > 0) sum += val;
        }
        std::cout << sum << std::endl;
    } else if (trait == "average") {
        double sum = 0;
        for (int val : all_elements) sum += val;
        std::cout << sum / all_elements.size() << std::endl;
    } else if (trait == "sigma") {
        double mean = 0;
        for (int val : all_elements) mean += val;
        mean /= all_elements.size();
        double variance = 0;
        for (int val : all_elements) variance += (val - mean) * (val - mean);
        variance /= all_elements.size();
        std::cout << std::sqrt(variance) << std::endl;
    } else if (trait == "dobsov") {
        std::cout << input_files.size() << std::endl;
    } else {
        std::cout << "NOT SUPPORTED" << std::endl;
        return 5;
    }

    return 0;
}
