#include <iostream>
#include <cstdlib>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: ./lab trait" << std::endl;
        return 4;
    }
    std::string trait = argv[1];
    int size = 0;
    std::cin >> size;
    int* arr = new int[size];
    for (int i = 0; i < size; ++i) {
        std::cin >> arr[i];
    }
    if (trait == "size") {
        std::cout << size << std::endl;
    } else {
        std::cout << "NOT SUPPORTED" << std::endl;
    }
    delete[] arr;
    return 0;
}
