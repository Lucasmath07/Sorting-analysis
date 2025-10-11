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

/**
 * @brief Gerencia a escolha dos algoritmos de ordenação
 * A classe SortingCollection armazena um conjunto de algoritmos de ordenação
 * disponíveis e pode ser inicializada com um subconjunto específico para ser usado
 * em um teste. Ela guarda os nomes e os ponteiros para as funções dos algoritmos de 
 * ordenação em vetores paralelos associados pelo map.
 */
class SortingCollection{
public:
    /**
     * @brief Construtor que carrega um conjunto específico de algoritmos.
     * @param algorithms_to_load Um vetor de strings com os nomes dos algoritmos
     * a serem colocados no vetor de ponteiros para funções e no vetor de nomes.
     */
  SortingCollection(const std::vector<std::string>& algorithms_to_test);
  /**
   * @brief Retorna o nome do algoritmo do indice desejo.
   * @return Uma string com o nome do algoritmo.
   */
  std::string get_sort_name(size_t indice);
  /**
   * @brief Retorna o algoritmo do indice atual do vetor sort_algorthms.
   * @param indice O indice do algoritmo desejado.
   * @return Um SortAlgorithmPtr (ponteiro de função) para o algoritmo de ordenação.
   */
  SortAlgorithmPtr get_algorithm(size_t indice);
  /**
   * @brief Retorna o número de algoritmos ques estão atualmente no vetor sort_algorthms.
   * @return O número de algoritmos como um size_t.
   */
  unsigned long get_algorithm_collection_size();
 
private:
  std::vector<std::string> sorting_names;
  std::vector<SortAlgorithmPtr> sort_algorthms; 
 
};


#endif