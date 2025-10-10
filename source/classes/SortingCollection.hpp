#ifndef SORTINGCOLLECTION_HPP
#define SORTINGCOLLECTION_HPP
#include <iostream>
#include <map>
#include <functional>
#include <vector>
#include "../lib/sorting.h"
#include <map>
#include <string>
#include "../utilities/utilities.hpp"

using Comparator = std::function<bool(const unsigned long&, const unsigned long&)>; //define o tipo de função comparator


using SortAlgorithmPtr = void (*)(unsigned long*, unsigned long*, Comparator); //ponteiro para funções

class SortingCollection{
public:
  SortingCollection(const std::vector<std::string>& algorithms_to_test);
  
  std::string get_sort_name(size_t indice);
  SortAlgorithmPtr get_algorithm(size_t indice);
  unsigned long get_algorithm_collection_size();
 
private:
  std::vector<std::string> sorting_names;
  std::vector<SortAlgorithmPtr> sort_algorthms; 
 
};


#endif