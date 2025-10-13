/*!
 * @file main.cpp
 * Benchmarking suit to compare sorting algorithms under various situations.
 */

#include <algorithm>
#include <cassert>
#include <chrono>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <random>
#include <numeric>
#include <fstream>
#include <map>
#include "lib/sorting.h"
#include "classes/DataSet.hpp"
#include "classes/SortingCollection.hpp"
#include "utilities/utilities.hpp"

//== ALIASES
/// Data type we are working with.
using value_type = unsigned long;
/// Size type.
using size_type = unsigned long;
/// Comparator alias (necessary to create a SortingCollection object).
using Comparator = std::function<bool(const value_type &, const value_type &)>;
/// Alias for duration measurement.
using duration_t = std::chrono::duration<double>;

using std::function;

//using Compare = std::function<bool(const unsigned long&, const unsigned long&)>;

/// The running options
struct RunningOptions {
  constexpr static size_t min_sample_sz{256};     //!< Minimum sample size.
  constexpr static size_t max_sample_sz{1048576}; //!< Maximum sample size.
  constexpr static int n_samples{33}; //!< The number of samples to collect.
  constexpr static short n_runs{5};   //!< How many runs per average.
  /// Returns the sample size step, based on the `[min,max]` sample sizes and #
  /// of samples.
  static size_type sample_step() {
    return static_cast<float>(max_sample_sz - min_sample_sz) / (n_samples - 1);
  }
};

//== The main function, entry point.
int main(int argc, char *argv[]) {
    RunningOptions run_options;
    FormattingOptions formatting;

    //cenários de teste
    DataSet<value_type> teste({
        //no_desc,
        //no_asc, 
        all_random
        //sorted_25,
        //sorted_50,
        //sorted_75
    }, run_options.max_sample_sz);

    //algoritmos de ordenação para testar
    SortingCollection collection_algorithm({
        "radix",
        //"insertion",
        //"selection",
        //"bubble",
        //"shell",
        //"merge",
        //"quick"
        
    });


    while(!teste.has_ended()){ //percorre o vetor de Scenarios
      std::string filename = "output_"+teste.get_current_scenario_name()+".dat";//muda o nome do arquivo a cada cenario de teste
      std::ofstream out_file(filename);

      if(!out_file.is_open()){
        exit(EXIT_FAILURE);
      }

      std::cout << "Executando cenário: " << teste.get_current_scenario_name() << "\n";

      out_file << " # Tamanho";
      for(size_t i = 0; i < collection_algorithm.get_algorithm_collection_size();i++){ //escreve o nome dos algoritmos que estão sendo analisados
        out_file << std::setw(formatting.field_width) << collection_algorithm.get_sort_name(i);
      }
      out_file << "\n";

      unsigned long step = run_options.sample_step();

      for(size_t i = 0; i < run_options.n_samples;i++){ //vai incrementando o tamanho das amostras
        
        //teste.restore_data(size);
        unsigned long current_size = run_options.min_sample_sz + i*step; //atualiza o tamanho atual
        teste.generate_data(current_size);

        out_file <<  std::setw(formatting.field_width) << current_size;

        for(size_t alg = 0; alg < collection_algorithm.get_algorithm_collection_size();alg++){ //percorre cada algoritmo
          SortAlgorithmPtr algorithm_test = collection_algorithm.get_algorithm(alg); //ponteiro para função recebe o valor(tipo função) do algoritmo atual
          
          std::chrono::duration<double, std::milli> time(0.0); //variavel para guardar a média de tempo de execuçao
          
          for(int run = 0; run < run_options.n_runs; run++){ //roda cada algoritmo 5 vezes para pegar a media de tempo
            teste.restore_data(current_size);

            auto start = std::chrono::steady_clock::now();
            algorithm_test(teste.get_data_begin(),teste.get_data_end(current_size),compare);
            auto end = std::chrono::steady_clock::now();

            std::chrono::duration<double, std::milli> duration = end - start;

            time += (duration-time)/(run+1.0); //media progressiva
          }
          out_file << std::setw(formatting.field_width) << std::fixed << std::setprecision(formatting.precision) <<time.count(); //fixa o valor do tempo com 3 casas deciamais
        }
        out_file << "\n";
      }
      out_file.close();
      std::cout << "Cenário: " << teste.get_current_scenario_name() << " 100% executado.\n\n";
      teste.next(); //avança para o próximo cenário 
    }
    
    return EXIT_SUCCESS;
}