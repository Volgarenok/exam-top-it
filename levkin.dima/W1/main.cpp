#include <iostream>
#include <iostream>
#include "main.hpp"

namespace levkin
{
    size_t** expand_double_ptr(size_t** in, size_t old_sz, size_t new_sz);
    size_t* expand_size_t(size_t* in, size_t old_sz, size_t new_sz);
}
int main(int argc, char* argv[]) {
    
    if (argc != 2)
    {
        std::cerr << "bad args\n";
        return 4;
    }
    
    size_t capacity = 1;
    size_t count = 0;
    
    size_t** arrofarr = new size_t*[capacity];
    size_t* lengths = new size_t[capacity];
    size_t* current_arr = nullptr;
    int n;
    try
    {
        while (std::cin >> n) { 
            if (n < 0) {
                std::cerr << "bad el in seq\n";
                return 2;
            } else if (n == 0) {
                continue;
            }
    
            if (count >= capacity) {
                size_t new_capacity = capacity * 2;
                arrofarr = expand_double_ptr(arrofarr, capacity, new_capacity);
                lengths = expand_size_t(lengths, capacity, new_capacity);
                capacity = new_capacity;
            }
    
            size_t* current_arr = new size_t[n];
            for (int i = 0; i < n; ++i) {
                if (!(std::cin >> current_arr[i]))
                {
                    if (!std::cin.eof())
                    {
                        std::cerr << "bad number in seq\n";
                        return 2;
                    }
                }
            }
    
            arrofarr[count] = current_arr;
            lengths[count] = n;
            count++;
        }
        if (std::cin.fail())
        {
            return 1;
        }
    } catch (const std::bad_alloc& e) {
        for (size_t i = 0; i < count; i++) {
            delete[] arrofarr[i];
        }
        delete[] arrofarr;
        delete[] lengths;
        delete[] current_arr;
        std::cerr << "bad alloc\n";
        return 1;
    }
    
    if (!count)
    {
        std::cerr << "i want more than zero elements!\n";
        return 3;
    }
    
    for (size_t i = 0; i < count; i++) {
        delete[] arrofarr[i];
    }
    delete[] arrofarr;
    delete[] lengths;

    return 0;
}




size_t** levkin::expand_double_ptr(size_t** in, size_t old_sz, size_t new_sz) {
    size_t** out = new size_t*[new_sz];
    for (size_t i = 0; i < old_sz; i++) {
        out[i] = in[i];
    }
    delete[] in;
    return out;
}

size_t* levkin::expand_size_t(size_t* in, size_t old_sz, size_t new_sz) {
    size_t* out = new size_t[new_sz];
    for (size_t i = 0; i < old_sz; i++) {
        out[i] = in[i];
    }
    delete[] in;
    return out;
}

