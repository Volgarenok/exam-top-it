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

    std::cout << "Trait: " << trait << std::endl;
    std::cout << "Output: " << output_file << std::endl;
    std::cout << "Input files: " << input_files.size() << std::endl;

    return 0;
}
