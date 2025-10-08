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
using std::function;

#include "lib/sorting.h"

//== ALIASES

/// Data type we are working with.
using value_type = long int;
/// Size type.
using size_type = long int;
/// Comparator alias (necessary to create a SortingCollection object).
using Comparator = std::function<bool(const value_type &, const value_type &)>;
/// Alias for duration measurement.
using duration_t = std::chrono::duration<double>;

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
      return "no descending";
    }
    else if(s == no_asc){
      return "no ascending";
    }
    else if(s == all_random){
      return "all random";
    }
    else if(s == sorted_25){
      return "sorted 25%";
    }
    else if(s == sorted_50){
      return "sorted 50%";
    }
    else if(s == sorted_75){
      return "sorted 75%";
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



    void generate_sorted_data(size_t current_size, double percent_to_unsort){
      for(size_t i = 0; i< current_size; ++i){
        backup_data[i] = i;
      }
      std::vector<size_t> indices(current_size);
      for(size_t i = 0; i< current_size; ++i){
        indices[i] = i;
      }

      std::random_device rd;
      std::mt19937 gen(rd());
      std::shuffle(indices.begin(), indices.end(), gen);

      auto unsort_part = current_size * percent_to_unsort;
      for(size_t i =0; i < unsort_part-1; i+=2){
        std::swap(backup_data[indices[i]], backup_data[indices[i+1]]);
      }
    }


    void generate_data(size_t current_size){ //metodo para gerar o cenario para o tamanho atual
        Scenario current_scenario = scenarios_to_test[current_scenario_idc];
        if(current_scenario == no_desc){
            for(size_t i = 0; i < current_size; ++i){
                backup_data[i] = random_generation(current_size);
            }
            std::sort(backup_data.data(),backup_data.data()+current_size);

        }
        else if(current_scenario == no_asc){

            for(size_t i = 0; i < current_size; ++i){
                backup_data[i] = random_generation(current_size);
            }
            std::sort(backup_data.data(), backup_data.data()+current_size, std::greater<unsigned long>()); //ordena na ordem decrescente

        }
        else if(current_scenario == all_random){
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


using Compare = std::function<bool(const unsigned long&, const unsigned long&)>;
using SortAlgorithmPtr = void (*)(unsigned long*, unsigned long*, Compare); //ponteiro para funções
class SortingCollection{
public:
  SortingCollection(){
    sorting_names = {
      "radix",
      "insertion",
      "selection",
      "bubble",
      "shell",
      "merge",
      "quick"
    };

    sort_algorthms = {
      sa::radix,
      sa::insertion,
      sa::selection,
      sa::bubble,
      sa::shell,
      sa::merge,
      sa::quick
    };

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
    unsigned long max_size = 10000;
    std::vector<Scenario> testes{no_asc,no_desc,sorted_25};
    DataSet<unsigned long> teste(testes, max_size);




    














  std::ostringstream data_line;
  // TODO: Create DataSets here.
  DataSet<value_type> dataset{ALL_RANDOM, SORTED_25};
  // TODO: Define the list of sorting alg. to run.
  SortingCollection<value_type, Comparator> collection_algorithm{insertion,
                                                                 selection};

  // FOR EACH DATA SCENARIO DO...
  while (not dataset.has_ended()) {
    // Open the output file for this dataset sceneario.
    // TODO... out_file

    // Sample step defines the increase in size for each new array.
    size_type sample_step{RunningOptions::sample_step()};
    // FOR EACH SAMPLE SIZE DO...
    for (auto ns{0}; ns < RunningOptions::n_samples; ++ns) {
      // FOR EACH SORTING ALGORITHM DO...
      while (not collection_algorithm.has_ended()) {
        // Reset the duration mean
        duration_t elapsed_time_mean{0.0};
        // Get a pointer to the algorithm to run in the list.
        curr_sorting_algo = collection_algorithm.get_algo_code();
        // Run each algorithm 'n_run' times and calculate a sample avarage for
        // each dependent variable.
        // FOR EACH RUN DO...
        for (auto ct_run(0); ct_run < RunningOptions::n_runs; ++ct_run) {
          auto start = std::chrono::steady_clock::now();
          //================================================================================
          curr_sorting_algo(dataset.begin_data(), dataset.end_data(), compare);
          //================================================================================
          auto end = std::chrono::steady_clock::now();
          auto diff(end - start);
          // -------------------------------------------------------------------------------
          // Calculating a running sample average.
          elapsed_time_mean =
              elapsed_time_mean +
              (diff - elapsed_time_mean) / static_cast<double>(ct_run + 1);
        }
        // TODO: Store the formatted elapsed time in the data line information.
        data_line << std::chrono::duration<double, std::milli>(elapsed_time_mean.count());
      }
      // DATA COLLECTION FOR THIS SAMPLE SIZE (ROW) ENDS HERE.
      // Send out data line to the output file.
      out_file << data_line.str() << '\n';
      // Reset dataline for the next row (sample size).
      data_line.str("");
    }
    // Go to the next active scenario.
    dataset.next();
    // Close the file corresponding to this dataset.
    out_file.close();
  } // Loop data scenarios.

  return EXIT_SUCCESS;
}
