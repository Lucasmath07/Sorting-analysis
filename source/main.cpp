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
using std::function;

#include "lib/sorting.h"

//== ALIASES
/// Data type we are working with.
using value_type = unsigned long;
/// Size type.
using size_type = long int;
/// Comparator alias (necessary to create a SortingCollection object).
using Comparator = std::function<bool(const value_type &, const value_type &)>;
/// Alias for duration measurement.
using duration_t = std::chrono::duration<double>;

using Compare = std::function<bool(const unsigned long&, const unsigned long&)>;

//== FUNCTION IMPLEMENTATION.

/// Print time difference in an humam readable form.
void print_diff(const std::chrono::time_point<std::chrono::steady_clock> &start,
                const std::chrono::time_point<std::chrono::steady_clock> &end) {
  auto diff = end - start;
  // Milliseconds (10^-3)
  std::cout << "\t\t>>> "
            << std::chrono::duration<double, std::milli>(diff).count() << " ms"
            << '\n';
  // Nanoseconds (10^-9)
  std::cout << "\t\t>>> "
            << std::chrono::duration<double, std::nano>(diff).count() << " ns"
            << '\n';
  // Seconds
  auto diff_sec = std::chrono::duration_cast<std::chrono::seconds>(diff);
  std::cout << "\t\t>>> " << diff_sec.count() << " s" << '\n';
}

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

/// Output formatting options.
struct FormattingOptions {
  constexpr static short field_width{10}; //!< Width of the data field.
  constexpr static short precision{3};    //!< Digits length.
};

/// Comparison function for the test experiment.
constexpr bool compare(const int &a, const int &b) { return (a < b); }


enum Scenario{
no_desc, //não decrescente
no_asc, //não crescente
all_random,
sorted_25,
sorted_50,
sorted_75
};

std::string Scenario_to_string(Scenario s){
    if(s == no_desc){
      return "no_descending";
    }
    else if(s == no_asc){
      return "no_ascending";
    }
    else if(s == all_random){
      return "all_random";
    }
    else if(s == sorted_25){
      return "sorted_25%";
    }
    else if(s == sorted_50){
      return "sorted_50%";
    }
    else if(s == sorted_75){
      return "sorted_75%";
    }
    else{
      return "nothing";
    }

}

unsigned long random_generation( unsigned long current_size){
    static std::random_device rd;  
    static std::mt19937 gen(rd()); 
    std::uniform_int_distribution<> distrib(0, current_size);
    return distrib(gen);
    
}
template <typename Data>
class DataSet{
  public:
    //construtor que recebe o tamanho maximo para os vetores e o vetor de cenarios
    DataSet(const std::vector<Scenario>& scenarios,size_t max_size) : scenarios_to_test(scenarios), current_scenario_idc(0)
    {
      test_data.resize(max_size); //modifica o tamanho do vector
      backup_data.resize(max_size);
    }
    
    bool has_ended(){ //metodo para saber os cenarios acabaram
      return current_scenario_idc >= scenarios_to_test.size(); //se não há mais cenarios para testar
    }

    void next(){ //metodo para avançar para o próximo cenario
      if(!has_ended()){
        current_scenario_idc++;
      }
    }

    std::string get_current_scenario_name(){ //metodo para printar o cenario atual
      if(has_ended()){
        return "finished";
      }
      return Scenario_to_string(scenarios_to_test[current_scenario_idc]);
    }



    void generate_sorted_data(size_t current_size, double percent_to_unsort){ //metodo para gerar os arrays parcialmente ordenados seguindo relatorio
      for(size_t i = 0; i< current_size; ++i){ //cria o array ordenado
        backup_data[i] = i;
      }
      std::vector<size_t> indices(current_size); 
      for(size_t i = 0; i< current_size; ++i){ //cria o array I ordenado
        indices[i] = i;
      }

      std::random_device rd;
      std::mt19937 gen(rd());
      std::shuffle(indices.begin(), indices.end(), gen);

      size_t unsort_part = current_size * percent_to_unsort; //ve a quantidade para desordenar
      for(size_t i =0; i < unsort_part-1; i+=2){
        std::swap(backup_data[indices[i]], backup_data[indices[i+1]]); //troca com valor aleatorio do indince
      }
    }


    void generate_data(size_t current_size){ //metodo para gerar o cenario para o tamanho atual
        Scenario current_scenario = scenarios_to_test[current_scenario_idc];
        if(current_scenario == no_desc){ //confirmar com Selan
            for(size_t i = 0; i < current_size; ++i){
                backup_data[i] = random_generation(current_size); 
            }
            std::sort(backup_data.data(),backup_data.data()+current_size);

        }
        else if(current_scenario == no_asc){  //confirmar com Selan

            for(size_t i = 0; i < current_size; ++i){
                backup_data[i] = random_generation(current_size);
            }
            std::sort(backup_data.data(), backup_data.data()+current_size, std::greater<unsigned long>()); //ordena na ordem decrescente

        }
        else if(current_scenario == all_random){ //confirmar com Selan
            for(size_t i = 0; i < current_size; ++i){
                backup_data[i] = random_generation(current_size);
            }
        }
        else if(current_scenario == sorted_25){
            generate_sorted_data(current_size, 0.75);
        }
        else if(current_scenario == sorted_50){
            generate_sorted_data(current_size, 0.50);
        }
        else if(current_scenario == sorted_75){
            generate_sorted_data(current_size, 0.25);
        }

    }

    void restore_data(size_t current_size){//metodo para restarurar o vetor a forma original
      std::copy(backup_data.begin(),backup_data.begin() + current_size, test_data.begin()); //copia os dados originais somente até onde foi modifcado para o vetor test_data
    }

    Data* get_data_begin(){
      return test_data.data(); 
    }
    Data* get_data_end(size_t current_size){
      return test_data.data() + current_size;
    }


  private:
    std::vector<Data> test_data;
    std::vector<Data> backup_data;

    std::vector<Scenario> scenarios_to_test;
    size_t current_scenario_idc; //indice do scenario que está sendo testado

};





using SortAlgorithmPtr = void (*)(unsigned long*, unsigned long*, Compare); //ponteiro para funções
class SortingCollection{
public:
  SortingCollection(const std::vector<std::string>& algorithms_to_test){
    std::map<std::string, SortAlgorithmPtr> test_alg = {
        {"radix", sa::radix<value_type,Compare>},
        {"insertion", sa::insertion<value_type,Compare>},
        {"selection", sa::selection<value_type,Compare>},
        {"bubble",  sa::bubble<value_type,Compare>},
        {"shell", sa::shell<value_type,Compare>},
        {"merge", sa::merge<value_type,Compare>},
        {"quick", sa::quick<value_type,Compare>}
    };
    for(auto& algs : algorithms_to_test){
      if(test_alg.count(algs)){ //se tem um elemento no map com esse nome
        sorting_names.push_back(algs);
        sort_algorthms.push_back(test_alg[algs]); //passando a chave e recebendo o valor
      }
    }

  }
  

  std::string get_sort_name(size_t indice){
    return sorting_names[indice];
  }
  SortAlgorithmPtr get_algorithm(size_t indice){
    return sort_algorthms[indice];
  }
  unsigned long get_algorithm_collection_size(){
    return sort_algorthms.size();
  }
 

private:
  std::vector<std::string> sorting_names;
  std::vector<SortAlgorithmPtr> sort_algorthms; 
 
};

















//== The main function, entry point.
int main(int argc, char *argv[]) {
    constexpr unsigned long max_size = 4096;
    constexpr unsigned long min_size = 256;
    constexpr int n_samples = 10;
    constexpr int n_runs = 5;

    //cenários de teste
    DataSet<value_type> teste({
        no_desc,  
        no_asc, 
        all_random,
        sorted_25,
        sorted_50,
        sorted_75
    }, max_size);

    //algoritmos de ordenação para testar
    SortingCollection collection_algorithm({
        "radix",
        "insertion",
        "selection",
        "bubble",
        "shell",
        "merge",
        "quick"
        
    });

    Compare small_cmp = std::less<value_type>();

    
    return EXIT_SUCCESS;
}
