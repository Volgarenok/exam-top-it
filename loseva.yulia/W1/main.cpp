#include <iostream>

struct Sequence
{
    int* data = nullptr;
    int size = 0;

    void clear()
    {
        delete[] data;
        data = nullptr;
    }
};
