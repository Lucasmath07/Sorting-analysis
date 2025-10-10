#ifndef DATASET_HPP
#define DATASET_HPP

#include <vector>
#include <string>
#include <numeric>
#include <random>
#include <algorithm>
#include "../utilities/utilities.hpp"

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
        std::swap(backup_data[indices[i]], backup_data[indices[i+1]]); //troca com valor aleatorio do indice
      }
    }


    void generate_data(size_t current_size){ //metodo para gerar o cenario para o tamanho atual
        Scenario current_scenario = scenarios_to_test[current_scenario_idc];
        if(current_scenario == no_desc){ 
            std::iota(backup_data.begin(),backup_data.end(),10000000);
        }
        else if(current_scenario == no_asc){ 

            std::iota(backup_data.begin(),backup_data.end(),10000000);
            std::sort(backup_data.data(), backup_data.data()+current_size, std::greater<unsigned long>()); //ordena na ordem decrescente

        }
        else if(current_scenario == all_random){ 
            std::iota(backup_data.begin(),backup_data.end(),10000000);

            std::random_device rd;
            std::mt19937 gen(rd());
            std::shuffle(backup_data.begin(), backup_data.end(), gen);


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
#endif