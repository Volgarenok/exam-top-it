#include <iostream>
#include <cstring>
#include <string>
namespace petrov {
  size_t size(const size_t ** arr, size_t r)
  {
    size_t result = 0;
    for (size_t i = 0; i < r; ++i){
      result += arr[i][0];
    }
    return result;
  }

  size_t positive(const size_t** arr, size_t r, size_t c){
    size_t result = 0;
    for (size_t i = 0; i < r; ++i) {
      for (size_t j = 0; i < c; ++j) {
        result += (arr[i][j] >= 0) ? 1 : 0;
      }
    }
    return result - r;
  }
  void negative(const size_t** arr, size_t r, size_t c) {
    return size(arr, r) - positive(arr, r, c)
  }
  int ** makeArray(size_t r, size_t c){
	  int ** mtx = new int*[r];
  	for(size_t i = 0; i < r; ++i){
	  	try{
	  		mtx[i] = new int[c];
	  	} catch(const std::bad_alloc &){
	  		rm(i, mtx);
		  	throw;
	  	}
  	}
  	return mtx;
  }
}
int main(int argc,const int** argv) {

}
