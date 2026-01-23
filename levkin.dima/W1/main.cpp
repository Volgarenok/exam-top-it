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
                std::cerr << "Ошибка: количество элементов не может быть отрицательным\n";
                return 1;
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
                if (!(std::cin >> current_arr[i])) break;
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
        delete[] current_arr
    }
    for (size_t i = 0; i < count; i++) {
        delete[] arrofarr[i];
    }
    delete[] arrofarr;
    delete[] lengths;

    return 0;
}