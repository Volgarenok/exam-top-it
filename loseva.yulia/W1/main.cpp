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
            for (size_t i = 0; i < count; ++i) {
              items[i].clear();
            }
         delete[] items;
        }
    }
    void add(int* d, int s)
    {
        Sequence* next = new(std::nothrow) Sequence[count + 1];
        if (!next) {
            delete[] d;
            exit(1);
        }
        for (size_t i = 0; i < count; ++i) {
           next[i] = items[i];
        }
        delete[] items;
        items = next;
        items[count].data = d;
        items[count].size = s;
        count++;
        total_elements += s;
    }
};
int cmp_int(const void* a, const void* b)
{
    int arg1 = *(const int*)a;
    int arg2 = *(const int*)b;
    if (arg1 < arg2) {
       return -1;
    }
    if (arg1 > arg2) {
      return 1;
    }
    return 0;
}
void read_input(Collection& col)
{
    int n;
    bool any_input = false;
    while (std::cin >> n)
    {
        any_input = true;
        if (n < 0) exit(2);
        int* buf = (n > 0) ? new(std::nothrow) int[n] : nullptr;
        if (n > 0 && !buf) exit(1);
        for (int i = 0; i < n; ++i)
        {
            if (!(std::cin >> buf[i]))
            {
                delete[] buf;
                exit(std::cin.eof() ? 7 : 2);
            }
        }
        col.add(buf, n);
    }
    if (!any_input) {
       exit(6);
    }
    if (col.total_elements == 0) {
       exit(3);
    }
}
