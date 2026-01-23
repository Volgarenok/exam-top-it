#include <iostream>
#include <string>
#include <iomanip>
#include <cmath>
#include <algorithm>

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
struct Collection
{
    Sequence* items = nullptr;
    size_t count = 0;
    long long total_elements = 0;
    ~Collection()
    {
        if (items)
        {
            for (size_t i = 0; i < count; ++i) items[i].clear();
            delete[] items;
        }
    }
    void add(int* d, int s)
    {
        Sequence* next = new(std::nothrow) Sequence[count + 1];
        if (!next)
        {
            delete[] d;
            exit(1);
        }
    }
};
