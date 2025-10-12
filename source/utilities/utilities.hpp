#ifndef UTILITIES_HPP
#define UTILITIES_HPP

#include <chrono>
#include <iostream>
#include <string>

using size_type = unsigned long;



/**
 * @struct FormattingOptions
 * @brief Agrupa constantes para a formatação da saída nos arquivos .dat.
 */
struct FormattingOptions { 
  constexpr static short field_width{20}; //!< Width of the data field.
  constexpr static short precision{10};    //!< Digits length.
};

/**
 * @brief Função de comparação para ordenação crescente.
 * @param  a O primeiro valor.
 * @param  b O segundo valor.
 * @return Verdadeiro se a < b e falso caso contrário.
 */
constexpr bool compare(const unsigned long &a, const unsigned long &b) { return (a < b); }
/**
 * @enum Scenario
 * @brief Enumera os 6 cenários de teste do projeto.
 */
enum Scenario{
no_desc, //não decrescente
no_asc, //não crescente
all_random,
sorted_25,
sorted_50,
sorted_75
};
/**
 * @brief Converte um valor do enum Scenario para uma string com seu nome.
 * @param s O valor do enum Scenario para ser convertido em string.
 * @return Uma string com o nome do enum Scenario passado.
 */
std::string Scenario_to_string(Scenario s);


#endif