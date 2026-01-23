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
};
