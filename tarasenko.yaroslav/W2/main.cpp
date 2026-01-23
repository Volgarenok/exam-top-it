#include <iostream>
#include <cstring>
#include <fstream>
#include <new>
#include <cmath>
#include <iomanip>

bool is_supported(const char * trait)
{
  const char * traits[] = {
    "size", "median", "maxln", "maxseq", "minln", "minseq",
    "negative", "positive", "medianln", "empty",
    "sum-negative", "sum-positive", "average", "sigma",
    "dobsov", "all"
  };
  const size_t n = sizeof(traits) / sizeof(traits[0]);
  for (size_t i = 0; i < n; ++i)
  {
    if (std::strcmp(traits[i], trait) == 0) return true;
  }
  return false;
}

static bool ensure_capacity_int(int*& a, size_t& cap, size_t need, size_t used_to_copy)
{
  if (need <= cap) return true;
  size_t new_cap = (cap == 0 ? 16 : cap);
  while (new_cap < need) new_cap *= 2;

  int* na = new (std::nothrow) int[new_cap];
  if (!na) return false;

  for (size_t i = 0; i < used_to_copy; ++i) na[i] = a[i];
  delete[] a;
  a = na;
  cap = new_cap;
  return true;
}

static void quicksort_int(int* a, long long l, long long r)
{
  long long i = l, j = r;
  int pivot = a[l + (r - l) / 2];
  while (i <= j)
  {
    while (a[i] < pivot) ++i;
    while (a[j] > pivot) --j;
    if (i <= j)
    {
      int t = a[i]; a[i] = a[j]; a[j] = t;
      ++i; --j;
    }
  }
  if (l < j) quicksort_int(a, l, j);
  if (i < r) quicksort_int(a, i, r);
}

static double median_sorted(const int* a, size_t n)
{
  if (n == 0) return 0.0;
  if (n % 2 == 1) return (double)a[n/2];
  long long x = a[n/2 - 1];
  long long y = a[n/2];
  return ((double)x + (double)y) / 2.0;
}

static void write_sequence_line(std::ofstream& out, size_t k, const int* elems)
{
  out << k;
  for (size_t i = 0; i < k; ++i) out << ' ' << elems[i];
  out << "\n";
}

static void print_seq_from_storage(size_t k, const int* stored_elems)
{
  
  std::cout << k;
  for (size_t i = 0; i < k; ++i) std::cout << ' ' << stored_elems[i];
  std::cout << "\n";
}

int main(int argc, char ** argv)
{
  
  if (argc < 4)
  {
    std::cerr << "incorrect arguments\n";
    return 4;
  }

  const char * trait = argv[1];
  const char * output_name = argv[2];

  
  std::ofstream out(output_name);
  if (!out)
  {
    std::cerr << "cannot open file\n";
    return 11;
  }

  
  int * all_nums = nullptr;
  size_t all_cap = 0;

  size_t count_of_empty = 0;
  size_t count_of_seq = 0;
  size_t sum_of_lens = 0;

  size_t cur_count = 0;
  size_t all_numbers_count = 0;

  long long sum_of_all = 0;

  size_t max_len = 0;
  size_t min_len = (size_t)-1; 

  size_t negative_count = 0;
  size_t positive_count = 0;

  long long sum_of_negative = 0;
  long long sum_of_positive = 0;

  int * max_seq = nullptr; 
  int * min_seq = nullptr;

  long long dobsov = 0;

  
  long double sumsq_all = 0.0L;

  
  int* lens = nullptr;
  size_t lens_cap = 0;

  bool have_any_numbers = false;    
  bool any_file_empty = false;      
  bool any_token_overall = false;   

  
  for (int fi = 3; fi < argc; ++fi)
  {
    std::ifstream in(argv[fi]);
    if (!in)
    {
      std::cerr << "cannot open file\n";
      
      delete[] all_nums;
      delete[] max_seq;
      delete[] min_seq;
      delete[] lens;
      return 11;
    }

    
    
    
    long long first_k;
    if (!(in >> first_k))
    {
      if (in.eof())
      {
        any_file_empty = true;
        continue; 
      }
      std::cerr << "incorrect input\n";
      delete[] all_nums;
      delete[] max_seq;
      delete[] min_seq;
      delete[] lens;
      return 2;
    }

    
    any_token_overall = true;

    
    
    
    in.unget(); 

    
    while (true)
    {
      long long k_ll;
      if (!(in >> k_ll))
      {
        if (in.eof()) break;
        std::cerr << "incorrect input\n";
        delete[] all_nums;
        delete[] max_seq;
        delete[] min_seq;
        delete[] lens;
        return 2;
      }

      if (k_ll < 0)
      {
        std::cerr << "incorrect input\n";
        delete[] all_nums;
        delete[] max_seq;
        delete[] min_seq;
        delete[] lens;
        return 2;
      }

      cur_count = (size_t)k_ll;

      
      if (!ensure_capacity_int(lens, lens_cap, count_of_seq + 1, count_of_seq))
      {
        std::cerr << "no memory\n";
        delete[] all_nums;
        delete[] max_seq;
        delete[] min_seq;
        delete[] lens;
        return 1;
      }
      lens[count_of_seq] = (int)cur_count;

      count_of_seq++;
      sum_of_lens += cur_count;

      if (cur_count == 0)
      {
        count_of_empty++;
        dobsov++; 
        
        out << 0 << "\n";

        
        if (cur_count > max_len) max_len = cur_count;
        if (cur_count < min_len) min_len = cur_count;

        continue;
      }

      
      int* nums = new (std::nothrow) int[cur_count];
      if (!nums)
      {
        std::cerr << "no memory\n";
        delete[] all_nums;
        delete[] max_seq;
        delete[] min_seq;
        delete[] lens;
        return 1;
      }

      
      if (!ensure_capacity_int(all_nums, all_cap, all_numbers_count + cur_count, all_numbers_count))
      {
        std::cerr << "no memory\n";
        delete[] nums;
        delete[] all_nums;
        delete[] max_seq;
        delete[] min_seq;
        delete[] lens;
        return 1;
      }

      long long seq_sum = 0;

      for (size_t i = 0; i < cur_count; ++i)
      {
        long long x_ll;
        if (!(in >> x_ll))
        {
          delete[] nums;
          if (in.eof())
          {
            std::cerr << "unexpected eof\n";
            delete[] all_nums;
            delete[] max_seq;
            delete[] min_seq;
            delete[] lens;
            return 13; 
          }
          std::cerr << "incorrect input\n";
          delete[] all_nums;
          delete[] max_seq;
          delete[] min_seq;
          delete[] lens;
          return 2;
        }

        int current = (int)x_ll;
        nums[i] = current;

        all_nums[all_numbers_count++] = current;
        sum_of_all += current;
        sumsq_all += (long double)current * (long double)current;

        seq_sum += current;

        if (current < 0)
        {
          negative_count++;
          sum_of_negative += current;
        }
        else if (current > 0)
        {
          positive_count++;
          sum_of_positive += current;
        }
      }

      if (seq_sum < 61) dobsov++;

      have_any_numbers = true;

      
      write_sequence_line(out, cur_count, nums);

      
      if (cur_count > max_len) max_len = cur_count;
      if (cur_count < min_len) min_len = cur_count;

      
      if (cur_count == max_len)
      {
        
        
        
      }
      
      static size_t stored_max_len = 0;
      static size_t stored_min_len = (size_t)-1;

      if (cur_count > stored_max_len)
      {
        delete[] max_seq;
        max_seq = new (std::nothrow) int[cur_count];
        if (!max_seq)
        {
          std::cerr << "no memory\n";
          delete[] nums;
          delete[] all_nums;
          delete[] min_seq;
          delete[] lens;
          return 1;
        }
        for (size_t i = 0; i < cur_count; ++i) max_seq[i] = nums[i];
        stored_max_len = cur_count;
      }

      if (cur_count < stored_min_len)
      {
        delete[] min_seq;
        min_seq = new (std::nothrow) int[cur_count];
        if (!min_seq)
        {
          std::cerr << "no memory\n";
          delete[] nums;
          delete[] all_nums;
          delete[] max_seq;
          delete[] lens;
          return 1;
        }
        for (size_t i = 0; i < cur_count; ++i) min_seq[i] = nums[i];
        stored_min_len = cur_count;
      }

      delete[] nums;
    }
  }

  
  if (any_file_empty)
  {
    std::cerr << "empty file\n";
    delete[] all_nums;
    delete[] max_seq;
    delete[] min_seq;
    delete[] lens;
    return 12;
  }

  
  
  if (!any_token_overall)
  {
    std::cerr << "empty input\n";
    delete[] all_nums;
    delete[] max_seq;
    delete[] min_seq;
    delete[] lens;
    return 12;
  }

  
  if (!have_any_numbers)
  {
    std::cerr << "no elements\n";
    delete[] all_nums;
    delete[] max_seq;
    delete[] min_seq;
    delete[] lens;
    return 3;
  }

  
  if (!is_supported(trait))
  {
    std::cout << "<NOT SUPPORT>\n";
    delete[] all_nums;
    delete[] max_seq;
    delete[] min_seq;
    delete[] lens;
    return 5;
  }

  
  double average = (double)((long double)sum_of_all / (long double)all_numbers_count);

  long double mean = (long double)sum_of_all / (long double)all_numbers_count;
  long double ex2 = sumsq_all / (long double)all_numbers_count;
  long double var = ex2 - mean * mean;
  if (var < 0 && var > -1e-18L) var = 0;
  double sigma = std::sqrt((double)var);

  int* sorted_all = nullptr;
  int* sorted_lens = nullptr;

  auto ensure_sorted_all = [&]() -> int {
    if (sorted_all) return 0;
    sorted_all = new (std::nothrow) int[all_numbers_count];
    if (!sorted_all) return 1;
    for (size_t i = 0; i < all_numbers_count; ++i) sorted_all[i] = all_nums[i];
    quicksort_int(sorted_all, 0, (long long)all_numbers_count - 1);
    return 0;
  };

  auto ensure_sorted_lens = [&]() -> int {
    if (sorted_lens) return 0;
    sorted_lens = new (std::nothrow) int[count_of_seq];
    if (!sorted_lens) return 1;
    for (size_t i = 0; i < count_of_seq; ++i) sorted_lens[i] = lens[i];
    quicksort_int(sorted_lens, 0, (long long)count_of_seq - 1);
    return 0;
  };

  auto print_trait = [&](const char* t)
  {
    if (std::strcmp(t, "size") == 0)
    {
      std::cout << all_numbers_count << "\n";
    }
    else if (std::strcmp(t, "maxln") == 0)
    {
      std::cout << max_len << "\n";
    }
    else if (std::strcmp(t, "minln") == 0)
    {
      std::cout << min_len << "\n";
    }
    else if (std::strcmp(t, "maxseq") == 0)
    {
      
      
      
      print_seq_from_storage(max_len, max_seq);
    }
    else if (std::strcmp(t, "minseq") == 0)
    {
      print_seq_from_storage(min_len, min_seq);
    }
    else if (std::strcmp(t, "negative") == 0)
    {
      std::cout << negative_count << "\n";
    }
    else if (std::strcmp(t, "positive") == 0)
    {
      std::cout << positive_count << "\n";
    }
    else if (std::strcmp(t, "sum-negative") == 0)
    {
      std::cout << sum_of_negative << "\n";
    }
    else if (std::strcmp(t, "sum-positive") == 0)
    {
      std::cout << sum_of_positive << "\n";
    }
    else if (std::strcmp(t, "empty") == 0)
    {
      std::cout << count_of_empty << "\n";
    }
    else if (std::strcmp(t, "average") == 0)
    {
      std::cout << std::setprecision(15) << average << "\n";
    }
    else if (std::strcmp(t, "sigma") == 0)
    {
      std::cout << std::setprecision(15) << sigma << "\n";
    }
    else if (std::strcmp(t, "dobsov") == 0)
    {
      std::cout << dobsov << "\n";
    }
    else if (std::strcmp(t, "median") == 0)
    {
      if (ensure_sorted_all() != 0) { std::cerr << "no memory\n"; std::exit(1); }
      std::cout << std::setprecision(15) << median_sorted(sorted_all, all_numbers_count) << "\n";
    }
    else if (std::strcmp(t, "medianln") == 0)
    {
      if (ensure_sorted_lens() != 0) { std::cerr << "no memory\n"; std::exit(1); }
      std::cout << std::setprecision(15) << median_sorted(sorted_lens, count_of_seq) << "\n";
    }
  };

  if (std::strcmp(trait, "all") != 0)
  {
    print_trait(trait);
  }
  else
  {
    const char* order[] = {
      "size","median","maxln","maxseq","minln","minseq",
      "negative","positive","medianln","empty",
      "sum-negative","sum-positive","average","sigma","dobsov"
    };
    const size_t n = sizeof(order)/sizeof(order[0]);
    for (size_t i = 0; i < n; ++i) print_trait(order[i]);
  }

  delete[] all_nums;
  delete[] max_seq;
  delete[] min_seq;
  delete[] lens;
  delete[] sorted_all;
  delete[] sorted_lens;

  return 0;
}
