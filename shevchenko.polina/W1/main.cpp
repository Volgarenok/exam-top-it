#include <iostream>

namespace shevchenko
{
void memory();
int add_seq();
void size();
void negative();
void positive();
void average();
int process_trait();
}
int** seq = nullptr;
int* sizes = nullptr;
int count = 0;
int total = 0;

void memory()
{
    if (seq)
    {
        for (int i = 0; i < count; i++)
        {
            delete[] seq[i];
        }
        delete[] seq;
    }
    if (sizes)
    {
        delete[] sizes;
    }
}

int add_seq(int size)
{
    int** new_seq = new int*[count + 1];
    int* new_sizes = new int[count + 1];
    
    if (!new_seq || !new_sizes)
    {
        if (new_seq)
        {
            delete[] new_seq;
        }
        if (new_sizes)
        {
            delete[] new_sizes;
        }
        return 1;
    }
    
    for (int i = 0; i < count; i++)
    {
        new_seq[i] = seq[i];
        new_sizes[i] = sizes[i];
    }
    
    delete[] seq;
    delete[] sizes;
    
    seq = new_seq;
    sizes = new_sizes;
    
    seq[count] = new int[size];
    if (!seq[count])
    {
        return 1;
    }
    
    sizes[count] = size;
    count++;
    total += size;
    
    return 0;
}


void size()
{
    std::cout << total << "\n";
}

void negative()
{
    int cnt = 0;
    for (int i = 0; i < count; i++)
    {
        for (int j = 0; j < sizes[i]; j++)
        {
            if (seq[i][j] < 0)
            {
                cnt++;
            }
        }
    }
    std::cout << cnt << "\n";
}

void positive()
{
    int cnt = 0;
    for (int i = 0; i < count; i++)
    {
        for (int j = 0; j < sizes[i]; j++)
        {
            if (seq[i][j] > 0)
            {
                cnt++;
            }
        }
    }
    std::cout << cnt << "\n";
}

void average()
{
    if (total == 0)
    {
        std::cout << "0\n";
        return;
    }
    
    double sum = 0;
    for (int i = 0; i < count; i++)
    {
        for (int j = 0; j < sizes[i]; j++)
        {
            sum += seq[i][j];
        }
    }
    std::cout << sum / total << "\n";
}

int process_trait(const char* trait)
{
    if (std::string(trait) == "size")
    {
        size();
    }
    else if (std::string(trait) == "negative")
    {
        negative();
    }
    else if (std::string(trait) == "positive")
    {
        positive();
    }
    else if (std::string(trait) == "average")
    {
        average();
    }
    else {
        std::cout << "<NOT SUPPORT>\n";
        return 5;
    }
    return 0;
}

int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        std::cerr << "invalid number of arguments\n";
        return 4;
    }
    
    if (std::cin.peek() == EOF)
    {
        std::cerr << "empty input\n";
        return 6;
    }
    int has_elements = 0;
    
    while (std::cin.peek() != EOF)
    {
        int size;
        std::cin >> size;
        
        if (!std::cin)
        {
            if (std::cin.eof() && count == 0)
            {
                std::cerr << "empty input\n";
                memory();
                return 6;
            }
            break;
        }
        
        if (size < 0)
        {
            std::cerr << "negative sequence size\n";
            memory();
            return 2;
        }
        
    int result = add_seq(size);
    if (result != 0)
    {
        std::cerr << "memory allocation failed\n";
        memory();
        return result;
    }
    for (int i = 0; i < size; i++)
    {
        int element;
        std::cin >> element;
            
        if (!std::cin)
        {
            std::cerr << "unexpected EOF while reading sequence elements\n";
            memory();
            return 7;
        }
            
        seq[count - 1][i] = element;
        has_elements = 1;
      }
    }
    if (!has_elements)
    {
        std::cerr << "no elements in sequences\n";
        memory();
        return 3;
    }
    
    int result = process_trait(argv[1]);
    memory();
    return result;
}
