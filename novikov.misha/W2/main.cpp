#include <iostream>
#include <fstream>
#include <vector>
#include <string>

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

    return 0;
}
