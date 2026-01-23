#include <iostream>
#include <iostream>

size_t** expand_double_ptr(size_t** in, size_t old_sz, size_t new_sz) {
    size_t** out = new size_t*[new_sz];
    for (size_t i = 0; i < old_sz; i++) {
        out[i] = in[i];
    }
    delete[] in;
    return out;
}

size_t* expand_size_t(size_t* in, size_t old_sz, size_t new_sz) {
    size_t* out = new size_t[new_sz];
    for (size_t i = 0; i < old_sz; i++) {
        out[i] = in[i];
    }
    delete[] in;
    return out;
}

int main(int argc, char* argv[]) {
    size_t amount = 1, filled = 0;
    size_t * arrofarr = new size_t[amount];
    size_t * lengths = new size_t[amount];
    int n;
    while (std::cin >> n) {
        if (n < 0) {
            std::cout << "Из-за вас пришлось int делать\n";
            throw return 1;
        } else if (n == 0) {
            continue;
        }
        
        if 
        
        size_t* arr = new size_t[n];

        for (int i = 0; i < n; ++i) {
            std::cin >> arr[i];
        }
      
        for (int i = 0; i < n; ++i) {
            std::cout << arr[i] << " ";
        }
        std::cout << "\n";

        delete[] arr;
    }

    return 0;
}