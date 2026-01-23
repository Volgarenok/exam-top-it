#include <iostream>
#include <iostream>

int main(int argc, char* argv[]) {
    int n;
        
    while (std::cin >> n && n > 0) {
        int* arr = new int[n];

        for (int i = 0; i < n; ++i) {
            std::cin >> arr[i];
        }

      
        for (int i = 0; i < n; ++i) {
            std::cout << arr[i] << " ";
        }
        std::cout << std::endl;

        delete[] arr;
    }

    return 0;
}
