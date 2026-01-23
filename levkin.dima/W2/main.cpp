#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <cstring>
namespace levkin
{
    long long **expand_double_ptr(long long **in, size_t old_sz, size_t new_sz);
    size_t *expand_size_t(size_t *in, size_t old_sz, size_t new_sz);

    size_t get_total_size(long long **arrofarr, size_t *lengths, size_t count);
    double median(long long **arrofarr, size_t *lengths, size_t count);
    size_t maxln(size_t *lengths, size_t count);
    void maxseq(long long **arrofarr, size_t *lengths, size_t count);
    size_t minln(size_t *lengths, size_t count);
    void minseq(long long **arrofarr, size_t *lengths, size_t count);
    size_t negative(long long **arrofarr, size_t *lengths, size_t count);
    size_t positive(long long **arrofarr, size_t *lengths, size_t count);
    double medianln(size_t *lengths, size_t count);
    size_t empty(size_t *lengths, size_t count);
    long long sum_negative(long long **arrofarr, size_t *lengths, size_t count);
    long long sum_positive(long long **arrofarr, size_t *lengths, size_t count);
    double average(long long **arrofarr, size_t *lengths, size_t count);
    double sigma(long long **arrofarr, size_t *lengths, size_t count);
    size_t dobsov(long long **arrofarr, size_t *lengths, size_t count);
    void all(long long **arrofarr, size_t *lengths, size_t count);

    int execute_trait(const char *trait, long long **arrofarr, size_t *lengths, size_t count);
}

int main(int argc, char *argv[])
{
    if (argc < 4)
    {
        std::cerr << "bad args\n";
        return 4;
    }

    const char *trait_req = argv[1];
    const char *output_filename = argv[2];

    std::ofstream output_file(output_filename);
    if (!output_file.is_open())
    {
        std::cerr << "cannot open output file\n";
        return 11;
    }

    size_t capacity = 10, count = 0;
    long long **arrofarr = new long long *[capacity];
    size_t *lengths = new size_t[capacity];

    bool has_input = false;
    for (int i = 3; i < argc; ++i)
    {
        std::ifstream input_file(argv[i]);
        if (!input_file.is_open())
        {
            std::cerr << "cannot open input file\n";
            return 11;
        }

        long long n;
        if (!(input_file >> n))
        {
            std::cerr << "empty file\n";
            return 12;
        }

        if (n < 0)
        {
            std::cerr << "bad len\n";
            return 2;
        }

        if (count >= capacity)
        {
            arrofarr = levkin::expand_double_ptr(arrofarr, capacity, capacity * 2);
            lengths = levkin::expand_size_t(lengths, capacity, capacity * 2);
            capacity *= 2;
        }

        size_t len = static_cast<size_t>(n);
        lengths[count] = len;
        arrofarr[count] = new long long[len];

        for (size_t j = 0; j < len; ++j)
        {
            if (!(input_file >> arrofarr[count][j]))
            {
                std::cerr << "incomplete sequence\n";
                return 13;
            }
        }

        for (size_t j = 0; j < len; ++j)
        {
            output_file << arrofarr[count][j] << " ";
        }
        output_file << "\n";

        count++;
        has_input = true;
    }

    if (!has_input)
    {
        return 6;
    }

    if (levkin::get_total_size(arrofarr, lengths, count) == 0)
    {
        return 3;
    }

    int status = levkin::execute_trait(trait_req, arrofarr, lengths, count);

    for (size_t i = 0; i < count; i++)
        delete[] arrofarr[i];
    delete[] arrofarr;
    delete[] lengths;
    return status;
}

namespace levkin
{
    int execute_trait(const char *trait, long long **arrofarr, size_t *lengths, size_t count)
    {
        const char *traits[] = {
            "size", "median", "maxln", "maxseq", "minln", "minseq", "negative", "positive",
            "medianln", "empty", "sum-negative", "sum-positive", "average", "sigma", "dobsov", "all"};

        int idx = -1;
        for (int i = 0; i < 16; ++i)
        {
            if (strcmp(traits[i], trait) == 0)
            {
                idx = i;
                break;
            }
        }

        switch (idx)
        {
        case 0:
            std::cout << get_total_size(arrofarr, lengths, count) << "\n";
            break;
        case 1:
            std::cout << median(arrofarr, lengths, count) << "\n";
            break;
        case 2:
            std::cout << maxln(lengths, count) << "\n";
            break;
        case 3:
            maxseq(arrofarr, lengths, count);
            break;
        case 4:
            std::cout << minln(lengths, count) << "\n";
            break;
        case 5:
            minseq(arrofarr, lengths, count);
            break;
        case 6:
            std::cout << negative(arrofarr, lengths, count) << "\n";
            break;
        case 7:
            std::cout << positive(arrofarr, lengths, count) << "\n";
            break;
        case 8:
            std::cout << medianln(lengths, count) << "\n";
            break;
        case 9:
            std::cout << empty(lengths, count) << "\n";
            break;
        case 10:
            std::cout << sum_negative(arrofarr, lengths, count) << "\n";
            break;
        case 11:
            std::cout << sum_positive(arrofarr, lengths, count) << "\n";
            break;
        case 12:
            std::cout << average(arrofarr, lengths, count) << "\n";
            break;
        case 13:
            std::cout << sigma(arrofarr, lengths, count) << "\n";
            break;
        case 14:
            std::cout << dobsov(arrofarr, lengths, count) << "\n";
            break;
        case 15:
            all(arrofarr, lengths, count);
            break;
        default:
            std::cerr << "Unknown characteristic\n";
            return 5;
        }
        return 0;
    }

    size_t get_total_size(long long **arrofarr, size_t *lengths, size_t count)
    {
        size_t total = 0;
        for (size_t i = 0; i < count; i++)
            total += lengths[i];
        return total;
    }

    double median(long long **arrofarr, size_t *lengths, size_t count)
    {
        size_t total_size = get_total_size(arrofarr, lengths, count);
        long long *all = new long long[total_size];
        size_t curr = 0;
        for (size_t i = 0; i < count; i++)
            for (size_t j = 0; j < lengths[i]; j++)
                all[curr++] = arrofarr[i][j];

        std::sort(all, all + total_size);
        double res = (total_size % 2 == 0)
                         ? (all[total_size / 2 - 1] + all[total_size / 2]) / 2.0
                         : all[total_size / 2];
        delete[] all;
        return res;
    }

    size_t maxln(size_t *lengths, size_t count)
    {
        size_t m = lengths[0];
        for (size_t i = 1; i < count; i++)
            if (lengths[i] > m)
                m = lengths[i];
        return m;
    }

    void maxseq(long long **arrofarr, size_t *lengths, size_t count)
    {
        size_t idx = 0;
        for (size_t i = 1; i < count; i++)
            if (lengths[i] > lengths[idx])
                idx = i;
        std::cout << lengths[idx];
        for (size_t j = 0; j < lengths[idx]; j++)
            std::cout << " " << arrofarr[idx][j];
        std::cout << "\n";
    }

    size_t minln(size_t *lengths, size_t count)
    {
        size_t m = lengths[0];
        for (size_t i = 1; i < count; i++)
            if (lengths[i] < m)
                m = lengths[i];
        return m;
    }

    void minseq(long long **arrofarr, size_t *lengths, size_t count)
    {
        size_t idx = 0;
        for (size_t i = 1; i < count; i++)
            if (lengths[i] < lengths[idx])
                idx = i;
        std::cout << lengths[idx];
        for (size_t j = 0; j < lengths[idx]; j++)
            std::cout << " " << arrofarr[idx][j];
        std::cout << "\n";
    }

    size_t negative(long long **arrofarr, size_t *lengths, size_t count)
    {
        size_t c = 0;
        for (size_t i = 0; i < count; i++)
            for (size_t j = 0; j < lengths[i]; j++)
                if (arrofarr[i][j] < 0)
                    c++;
        return c;
    }

    size_t positive(long long **arrofarr, size_t *lengths, size_t count)
    {
        size_t c = 0;
        for (size_t i = 0; i < count; i++)
            for (size_t j = 0; j < lengths[i]; j++)
                if (arrofarr[i][j] > 0)
                    c++;
        return c;
    }

    double medianln(size_t *lengths, size_t count)
    {
        size_t *temp = new size_t[count];
        for (size_t i = 0; i < count; i++)
            temp[i] = lengths[i];
        std::sort(temp, temp + count);
        double res = (count % 2 == 0) ? (temp[count / 2 - 1] + temp[count / 2]) / 2.0
                                      : temp[count / 2];
        delete[] temp;
        return res;
    }

    size_t empty(size_t *lengths, size_t count)
    {
        size_t c = 0;
        for (size_t i = 0; i < count; i++)
            if (lengths[i] == 0)
                c++;
        return c;
    }

    long long sum_negative(long long **arrofarr, size_t *lengths, size_t count)
    {
        long long s = 0;
        for (size_t i = 0; i < count; i++)
            for (size_t j = 0; j < lengths[i]; j++)
                if (arrofarr[i][j] < 0)
                    s += arrofarr[i][j];
        return s;
    }

    long long sum_positive(long long **arrofarr, size_t *lengths, size_t count)
    {
        long long s = 0;
        for (size_t i = 0; i < count; i++)
            for (size_t j = 0; j < lengths[i]; j++)
                if (arrofarr[i][j] > 0)
                    s += arrofarr[i][j];
        return s;
    }

    double average(long long **arrofarr, size_t *lengths, size_t count)
    {
        size_t ts = get_total_size(arrofarr, lengths, count);
        long long sum = 0;
        for (size_t i = 0; i < count; i++)
            for (size_t j = 0; j < lengths[i]; j++)
                sum += arrofarr[i][j];
        return static_cast<double>(sum) / ts;
    }

    double sigma(long long **arrofarr, size_t *lengths, size_t count)
    {
        size_t ts = get_total_size(arrofarr, lengths, count);
        double avg = average(arrofarr, lengths, count);
        double sum_sq_diff = 0;
        for (size_t i = 0; i < count; i++)
            for (size_t j = 0; j < lengths[i]; j++)
            {
                double diff = arrofarr[i][j] - avg;
                sum_sq_diff += diff * diff;
            }
        return std::sqrt(sum_sq_diff / ts);
    }

    size_t dobsov(long long **arrofarr, size_t *lengths, size_t count)
    {
        size_t c = 0;
        for (size_t i = 0; i < count; i++)
        {
            long long s = 0;
            for (size_t j = 0; j < lengths[i]; j++)
                s += arrofarr[i][j];
            if (s < 61)
                c++;
        }
        return c;
    }

    void all(long long **arrofarr, size_t *lengths, size_t count)
    {
        const char *all_traits[] = {
            "size", "median", "maxln", "maxseq", "minln", "minseq", "negative", "positive",
            "medianln", "empty", "sum-negative", "sum-positive", "average", "sigma", "dobsov"};

        for (int i = 0; i < 15; ++i)
        {
            std::cout << all_traits[i] << ": ";
            execute_trait(all_traits[i], arrofarr, lengths, count);
        }
    }

    long long **expand_double_ptr(long long **in, size_t old_sz, size_t new_sz)
    {
        long long **out = new long long *[new_sz];
        for (size_t i = 0; i < old_sz; i++)
            out[i] = in[i];
        delete[] in;
        return out;
    }

    size_t *expand_size_t(size_t *in, size_t old_sz, size_t new_sz)
    {
        size_t *out = new size_t[new_sz];
        for (size_t i = 0; i < old_sz; i++)
            out[i] = in[i];
        delete[] in;
        return out;
    }
}
