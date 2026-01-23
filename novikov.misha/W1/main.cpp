#include <iostream>
#include <cstdlib>
#include <algorithm>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: ./lab trait" << std::endl;
        return 4;
    }
    std::string trait = argv[1];
    int size = 0;
    if (!(std::cin >> size)) {
        std::cerr << "Error reading size" << std::endl;
        return 2;
    }
    int* arr = new int[size];
    for (int i = 0; i < size; ++i) {
        if (!(std::cin >> arr[i])) {
            std::cerr << "Error reading element" << std::endl;
            delete[] arr;
            return 2;
        }
    }
    if (trait == "size") {
        std::cout << size << std::endl;
    } else if (trait == "median") {
        std::sort(arr, arr + size);
        if (size % 2 == 0) {
            std::cout << (arr[size/2 - 1] + arr[size/2]) / 2.0 << std::endl;
        } else {
            std::cout << arr[size/2] << std::endl;
        }
    } else {
        std::cout << "NOT SUPPORTED" << std::endl;
    }
    delete[] arr;
    return 0;
}
