
#include "SortingCollection.hpp"

  SortingCollection::SortingCollection(const std::vector<std::string>& algorithms_to_test){
    std::map<std::string, SortAlgorithmPtr> test_alg = {
        {"radix", sa::radix<value_type,Comparator>},
        {"insertion", sa::insertion<value_type,Comparator>},
        {"selection", sa::selection<value_type,Comparator>},
        {"bubble",  sa::bubble<value_type,Comparator>},
        {"shell", sa::shell<value_type,Comparator>},
        {"merge", sa::merge<value_type,Comparator>},
        {"quick", sa::quick<value_type,Comparator>}
    };
    for(auto& algs : algorithms_to_test){
      if(test_alg.count(algs)){ //se tem um elemento no map com esse nome
        sorting_names.push_back(algs);
        sort_algorthms.push_back(test_alg[algs]); //passando a chave e recebendo o valor
      }
    }

  }
  

  std::string SortingCollection::get_sort_name(size_t indice){
    return sorting_names[indice];
  }
  SortAlgorithmPtr SortingCollection::get_algorithm(size_t indice){
    return sort_algorthms[indice];
  }
  unsigned long SortingCollection::get_algorithm_collection_size(){
    return sort_algorthms.size();
  }
 

