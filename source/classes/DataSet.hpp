#ifndef DATASET_HPP
#define DATASET_HPP

#include <vector>
#include <string>
#include <numeric>
#include <random>
#include <algorithm>
#include "../utilities/utilities.hpp"

/**
 * @brief Gerencia a geração de cenarios para testes dos algoritmos de ordenação.
 * Esta classe funciona como gerador de casos de teste.
 * Ela itera sobre uma lista de cenários (ordenado, reverso, aleatório, etc.)
 * e gera vetores de dados de acordo com o cenário atual. Tem um sistema de
 * backup e restauração para garantir que cada algoritmo testado receba o mesmo
 * conjunto de dados original.
 */
template <typename Data>
class DataSet{
  public:
    /**
   * @brief Construtor da classe DataSet.
   * @param scenarios Vetor contendo os cenários de teste a serem executados.
   * @param max_size Tamanho máximo para os vetores de dados
   */
    DataSet(const std::vector<Scenario>& scenarios,size_t max_size) : scenarios_to_test(scenarios), current_scenario_idc(0)
    {
      test_data.resize(max_size); //modifica o tamanho do vector
      backup_data.resize(max_size);
    }
    /**
     * @brief Verifica se todos os cenários de teste foram executados.
     * @return true se todos os cenários foram concluídos, false caso contrário.
     */
    bool has_ended(){ //metodo para saber os cenarios acabaram
      return current_scenario_idc >= scenarios_to_test.size(); //se não há mais cenarios para testar
    }
    /**
     * @brief Avança para o próximo cenário de teste da lista.
     * @note Não realiza nenhuma ação se todos os cenários já foram concluídos.
     */
    void next(){ //metodo para avançar para o próximo cenario
      if(!has_ended()){
        current_scenario_idc++;
      }
    }
    /**
     * @brief Retorna o nome do cenário de teste atual.
     * @return Uma string com o nome do cenário ou "finished" se não houver mais cenários.
     */
    std::string get_current_scenario_name(){ //metodo para printar o cenario atual
      if(has_ended()){
        return "finished";
      }
      return Scenario_to_string(scenarios_to_test[current_scenario_idc]);
    }


    /**
     * @brief Gera um conjunto de dados parcialmente ordenado.
     * @param current_size O tamanho do conjunto de dados a ser gerado.
     * @param percent_to_unsort A porcentagem (0.0 a 1.0) de elementos a serem desordenados.
     *
     * Cria um vetor ordenado e, em seguida, desordena uma porcentagem de seus
     * elementos trocando pares de posições escolhidas aleatoriamente.
     */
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

    /**
   * @brief Gera o conjunto de dados com base no cscenario e tamanho atuais.
   * @param current_size O tamanho do conjunto de dados a ser gerado no vetor de backup.
   * @note Esta função modifica apenas o backup_data. É necessário chamar restore_data para passar o conjunto obtido para o test_data.
   * O tamanho mínimo dos elementos é fixado em 10000000, que é o menor número com 8 dígitos.
   */ 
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
    /**
   * @brief Restaura o vetor que é ordenado test_data para o estado original.
   * @param current_size O número de elementos que serão copiados do backup para o vetor de teste.
   * @note Deve ser chamado antes de cada execução de um algoritmo de ordenação para restaurar o vetor.
   */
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