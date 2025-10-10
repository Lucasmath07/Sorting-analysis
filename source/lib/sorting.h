/*!
 * Several types of sorting algorithms that work on a data range.
 * @author Somebody
 * @date May 1st, 2023.
 * @file sorting.h
 */

#ifndef SORTING_H
#define SORTING_H

#include <sstream>
using std::ostringstream;
#include <iterator>
using std::next;
using std::ostream_iterator;
#include <functional>
using std::function;
using std::less;
#include <vector>
using std::vector;
#include <array>
using std::array;
#include <algorithm>
using std::copy;
using std::for_each;
using std::max_element;
#include <cmath>
using std::pow;
#include <string>
using std::string;
using std::to_string;

using value_type = unsigned long;
namespace sa { // sa = sorting algorithms
/// Prints out the range to a string and returns it to the client.
template <typename FwrdIt> std::string to_string(FwrdIt first, FwrdIt last) {
  std::ostringstream oss;
  oss << "[ ";
  while (first != last) {
    oss << *first++ << " ";
  }
  oss << "]";
  return oss.str();
}

//{{{ RADIX SORT
/*!
 * This function implements the Radix Sorting Algorithm based on the **less
 * significant digit** (LSD).
 *
 * @note There is no need for a comparison function to be passed as argument.
 *
 * @param first Pointer/iterator to the beginning of the range we wish to sort.
 * @param last Pointer/iterator to the location just past the last valid value
 * of the range we wish to sort.
 * @tparam FwrdIt A forward iterator to the range we need to sort.
 * @tparam Comparator A Comparator type function tha returns true if first
 * argument is less than the second argument.
 */
template <typename DataType, typename Comparator>
void radix(DataType *first, DataType *last, Comparator /*unused*/){

    auto n = std::distance(first, last);
    if(n<2){
        return;
    }

    auto biggest = *std::max_element(first, last);

    //std::vector<int> guarda[10]{};

    for(int divisor = 1; biggest / divisor > 0; divisor *= 10){ //vai multiplicando por 10 o divisor até chegar no digito mais significativo do mai numero
        std::vector<DataType> guarda[10]{};       //cria um vetor de vetores com 10 vetores em cada indice
        for(int i = 0; i < n; ++i){
            auto valor_atual = *(first+i);
            auto digito = (valor_atual / divisor) % 10; //calculo para ir percorrendo cada digito do nmero
            guarda[digito].push_back(valor_atual); //adiciona o numero a um vetor com idice = ao valor do digito
        }
        auto indice = 0;
        for(int i =0; i< 10; ++i){ //devolve ao vetor original
            for(DataType number : guarda[i]){
                *(first + indice) = number;
                ++indice;
            } 
        }
       
    }
    

  } // for to traverse the digits.


//}}} RADIX SORT

//{{{ INSERTION SORT
/// Implementation of the Insertion Sort algorithm.
template <typename DataType, typename Compare>
void insertion(DataType *first, DataType *last, Compare cmp) {
  auto* fast{first};
  while(fast != last){
   auto* runner =(fast);

    while(runner > first && cmp(*runner, *std::prev(runner))){
  
      std::iter_swap(runner, std::prev(runner));

      --runner;
    }
    
    ++fast;
  }
}
//}}} INSERTION SORT

//{{{ SELECTION SORT
template <typename DataType, typename Compare>
void selection(DataType *first, DataType *last, Compare cmp) {
    while(first != last){
      auto smallest{first};
      auto it = first;
      while(it != last){
          if(cmp(*it,*smallest)){
              smallest = it;
          }
          ++it;
    }
    std::iter_swap(first,smallest);
    ++first;
  }
}
//}}} SELECTION SORT

//{{{ BUBBLE SORT
template <typename DataType, typename Compare>
void bubble(DataType *first, DataType *last, Compare cmp) {
   if(first == last){
        return;
    }
    while(first != last){
        auto runner{first};
        while(runner != std::prev(last)){
            if(!cmp(*runner, *std::next(runner))){
                std::iter_swap(runner,std::next(runner));
            }
            
            ++runner;
        }
        --last;
    }
}
//}}} BUBBLE SORT

//{{{ SHELL SORT
template <typename DataType, typename Compare>
void shell(DataType *first, DataType *last, Compare cmp) {
    
    auto gap = std::distance(first,last)/2;

    while(gap > 0){

        auto new_first{first+gap};

        while(new_first != last){

            auto runner = new_first;

            while(runner >= (first + gap) && cmp(*runner, *(runner-gap))){

                std::iter_swap(runner, runner - gap);

                runner -= gap;
            }
            ++new_first;
        }
        gap = gap/2;
    }
}
//}}} SHELL SORT

//{{{ MERGE SORT
template <typename DataType, typename Compare>
void merge_helper(DataType* first, DataType* middle, DataType* last, Compare cmp){
  
  long n_left = middle - first;
  long n_right = last - middle;
  
  std::vector<value_type> vec_l(first, middle);
  std::vector<value_type> vec_r(middle, last);
  
  //copia a primeira metade para left e a segunda metade para right
 

  
  long left_index = 0;  
  long right_index = 0;

  while(left_index < n_left && right_index < n_right){
    if(cmp(vec_l[left_index], vec_r[right_index])){
      *first = vec_l[left_index];
      left_index++;
    }
    else{
      *first = vec_r[right_index];
      right_index++;
    }
    first++;
  }
  //para completar com os que sobraram (se sobraram)
  while(left_index < n_left){
    *first = vec_l[left_index];
    left_index++;
    first++;
  }
  while(right_index < n_right){
    *first = vec_r[right_index];
    right_index++;
    first++;
  }
  
}
template <typename DataType, typename Compare>
void merge(DataType *first, DataType *last, Compare cmp) {
  if (std::distance(first, last) < 2) { //se tem menos de 2 já está ordenado
        return;
    }
    auto middle = first + (last - first) / 2;
    //divide em dois
    merge(first,middle,cmp);
    merge (middle,last,cmp);
    merge_helper(first, middle, last, cmp);
}

//}}} MERGE SORT

//{{{ QUICK SORT
/// Quick sort implementation.

template <typename DataType, typename Compare>
void quick(DataType *first, DataType *last, Compare comp){
  if(std::distance(first,last) < 2){
        return;
    }
    
    //print(first, last);
    auto middle = first + (std::distance(first,last)/2);
    auto last_valid = std::prev(last);

    //comparações para encontrar a mediano entre os três valores
    if(comp(*middle, *first)){
      std::iter_swap(first, middle);
    }
    
    if(comp(*last_valid, *first)){
      std::iter_swap(first, last_valid);
    }
   
    if(comp(*last_valid, *middle)){
        std::iter_swap(middle, last_valid);
    }
    //o pivot é a mediana entre os três valores
    DataType pivot = *middle;
    
    auto i = first;
    auto j = std::prev(last);
    while (i <= j) {
        
        while(comp(*i, pivot)){//vai movendo i para a direita enquanto os elementos forem menores que o pivo
            i++;
        }
        
        while(comp(pivot, *j)){//move j para a esquerda enquanto os elementos forem maiores que o pivo
            j--;
        }
        
        if(i <= j){ //se os ponteiros ainda não se cruzaram troca os elementos de lugar
            std::iter_swap(i, j);
            i++;
            j--;
        }
    }
    if(first < j){
        quick(first, j + 1, comp); //ordena a partição da esquerda
    }
    if(i < last){
        quick(i, last, comp);//ordena a partição da direita
    }

}
//}}} QUICK SORT
}; // namespace sa
#endif // SORTING_H
