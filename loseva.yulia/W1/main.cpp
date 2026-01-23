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
int cmp_int(const void* a, const void* b)
{
    int arg1 = *(const int*)a;
    int arg2 = *(const int*)b;
    if (arg1 < arg2) return -1;
    if (arg1 > arg2) return 1;
    return 0;
}
void calculate(const Collection& col, const std::string& trait)
{
    if (trait == "size")
    {
        std::cout << col.total_elements << std::endl;
    }
    else if (trait == "median")
    {
        int* all = new int[col.total_elements];
        int idx = 0;
        for (int i = 0; i < col.count; ++i)
            for (int j = 0; j < col.items[i].size; ++j) all[idx++] = col.items[i].data[j];
        std::qsort(all, col.total_elements, sizeof(int), cmp_int);
        if (col.total_elements % 2 == 1) std::cout << all[col.total_elements / 2] << std::endl;
        else std::cout << std::fixed << std::setprecision(1) << (all[col.total_elements / 2 - 1] + all[col.total_elements / 2]) / 2.0 << std::endl;
        delete[] all;
    }
    else if (trait == "maxln")
    {
        int res = 0;
        for (int i = 0; i < col.count; ++i) if (col.items[i].size > res) res = col.items[i].size;
        std::cout << res << std::endl;
    }
    else if (trait == "maxseq")
    {
        int b = 0;
        for (int i = 1; i < col.count; ++i) if (col.items[i].size > col.items[b].size) b = i;
        std::cout << col.items[b].size;
        for (int j = 0; j < col.items[b].size; ++j) std::cout << " " << col.items[b].data[j];
        std::cout << std::endl;
    }
    else if (trait == "minln")
    {
        int res = col.items[0].size;
        for (int i = 1; i < col.count; ++i) if (col.items[i].size < res) res = col.items[i].size;
        std::cout << res << std::endl;
    }
    else if (trait == "minseq")
    {
        int b = 0;
        for (int i = 1; i < col.count; ++i) if (col.items[i].size < col.items[b].size) b = i;
        std::cout << col.items[b].size;
        for (int j = 0; j < col.items[b].size; ++j) std::cout << " " << col.items[b].data[j];
        std::cout << std::endl;
    }
    else if (trait == "negative")
    {
        long long c = 0;
        for (int i = 0; i < col.count; ++i)
            for (int j = 0; j < col.items[i].size; ++j) if (col.items[i].data[j] < 0) c++;
        std::cout << c << std::endl;
    }
    else if (trait == "positive")
    {
        long long c = 0;
        for (int i = 0; i < col.count; ++i)
            for (int j = 0; j < col.items[i].size; ++j) if (col.items[i].data[j] > 0) c++;
        std::cout << c << std::endl;
    }
    else if (trait == "medianln")
    {
        int* lens = new int[col.count];
        for (int i = 0; i < col.count; ++i) lens[i] = col.items[i].size;
        std::qsort(lens, col.count, sizeof(int), cmp_int);
        if (col.count % 2 == 1) std::cout << lens[col.count / 2] << std::endl;
        else std::cout << (lens[col.count / 2 - 1] + lens[col.count / 2]) / 2.0 << std::endl;
        delete[] lens;
    }
    else if (trait == "empty")
    {
        int c = 0;
        for (int i = 0; i < col.count; ++i) if (col.items[i].size == 0) c++;
        std::cout << c << std::endl;
    }
    else if (trait == "sum-negative")
    {
        long long s = 0;
        for (int i = 0; i < col.count; ++i)
            for (int j = 0; j < col.items[i].size; ++j) if (col.items[i].data[j] < 0) s += col.items[i].data[j];
        std::cout << s << std::endl;
    }
    else if (trait == "sum-positive")
    {
        long long s = 0;
        for (int i = 0; i < col.count; ++i)
            for (int j = 0; j < col.items[i].size; ++j) if (col.items[i].data[j] > 0) s += col.items[i].data[j];
        std::cout << s << std::endl;
    }
    else if (trait == "average")
    {
        long long s = 0;
        for (int i = 0; i < col.count; ++i)
            for (int j = 0; j < col.items[i].size; ++j) s += col.items[i].data[j];
        std::cout << std::fixed << std::setprecision(2) << (double)s / col.total_elements << std::endl;
    }
    else if (trait == "sigma")
    {
        double s1 = 0, s2 = 0;
        for (int i = 0; i < col.count; ++i)
            for (int j = 0; j < col.items[i].size; ++j) {
                s1 += col.items[i].data[j];
                s2 += (double)col.items[i].data[j] * col.items[i].data[j];
            }
        double avg = s1 / col.total_elements;
        std::cout << std::fixed << std::setprecision(2) << std::sqrt(s2 / col.total_elements - avg * avg) << std::endl;
    }
    else if (trait == "dobsov")
    {
        int c = 0;
        for (int i = 0; i < col.count; ++i) {
            long long s = 0;
            for (int j = 0; j < col.items[i].size; ++j) s += col.items[i].data[j];
            if (s < 61) c++;
        }
        std::cout << c << std::endl;
    }
    else if (trait == "all")
    {
        const char* l[] = {"size", "median", "maxln", "maxseq", "minln", "minseq", "negative", "positive", "medianln", "empty", "sum-negative", "sum-positive", "average", "sigma", "dobsov"};
        for (int i = 0; i < 15; ++i) { std::cout << l[i] << ": "; calculate(col, l[i]); }
    }
    else exit(5);
}
int main(int argc, char* argv[])
{
    if (argc != 2) return 4;
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    Collection col;
    read_input(col);
    calculate(col, argv[1]);
    return 0;
}
