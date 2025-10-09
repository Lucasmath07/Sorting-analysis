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



    void generate_sorted_data(size_t current_size, double percent_to_unsort){ //função para gerar array semi ordenados não contíguos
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
        std::swap(backup_data[indices[i]], backup_data[indices[i+1]]); //para não ser contíguo ele troca pares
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


int main(){
    //std::vector<Scenario> cenarios_de_teste{no_asc, no_desc, sorted_25, sorted_50, sorted_75};
    unsigned long max_size = 20;

    SortingCollection sort_alg({
      "merge"
    });
    DataSet<unsigned long> teste({
      //Scenario::no_desc,
      //Scenario::no_asc,
      Scenario::all_random,
      //Scenario::sorted_25,
      //Scenario::sorted_50,
      //Scenario::sorted_75
      }, max_size); 

    Compare small_cmp = std::less<unsigned long>();
    auto first = sort_alg;

 
    while(!teste.has_ended()){

            teste.generate_data(max_size);
            teste.restore_data(max_size);
            auto* first = teste.get_data_begin();
            auto* last = teste.get_data_end(max_size);

            std::cout << "Dados gerados para o cenario '" << teste.get_current_scenario_name() << "':\n";
            auto* it = first;
            while (it != last){
                std::cout << *it << " ";
                ++it;
            }
            std::cout << "\n";
            SortAlgorithmPtr current_alg = sort_alg.get_algorithm(0);
            for(unsigned long i = 0; i < sort_alg.get_algorithm_collection_size(); i++){
                teste.restore_data(max_size);
                auto* first = teste.get_data_begin();
                auto* last = teste.get_data_end(max_size);
                std::cout << "Dados gerados para o cenario '" << teste.get_current_scenario_name() << "':\n";
                auto* it1 = first;
                while (it1 != last){
                    std::cout << *it1 << " ";
                    ++it1;
                }
                std::cout << "Ordenando por: " << sort_alg.get_sort_name(i) << "\n";
                current_alg = sort_alg.get_algorithm(i);
                current_alg(teste.get_data_begin(),teste.get_data_end(max_size),small_cmp);
                //teste.generate_data(max_size);
                //teste.restore_data(max_size);

                first = teste.get_data_begin();
                last = teste.get_data_end(max_size);
                
                std::cout << "Array ordenado: " << "\n";
                auto* it = first;
                while (it != last){
                    std::cout << *it << " ";
                    ++it;
                }
                std::cout<< "\n\n";
            }
            
          
          teste.next();
          std::cout << "\n\n";
      }


    return 0;
}