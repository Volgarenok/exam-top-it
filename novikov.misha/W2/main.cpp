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

    for (const auto& file_name : input_files) {
        std::ifstream in(file_name);
        if (!in.is_open()) {
            std::cerr << "Cannot open input file: " << file_name << std::endl;
            return 11;
        }
        in.close();
    }

    std::cout << "Files opened successfully" << std::endl;

    return 0;
}
