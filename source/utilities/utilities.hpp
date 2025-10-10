#ifndef UTILITIES_HPP
#define UTILITIES_HPP

#include <chrono>
#include <iostream>
#include <string>

using size_type = unsigned long;

/// Print time difference in an humam readable form.
void print_diff(const std::chrono::time_point<std::chrono::steady_clock> &start,
                const std::chrono::time_point<std::chrono::steady_clock> &end);

/// Output formatting options.
struct FormattingOptions { 
  constexpr static short field_width{10}; //!< Width of the data field.
  constexpr static short precision{3};    //!< Digits length.
};

/// Comparison function for the test experiment.
constexpr bool compare(const unsigned long &a, const unsigned long &b) { return (a < b); }

enum Scenario{
no_desc, //não decrescente
no_asc, //não crescente
all_random,
sorted_25,
sorted_50,
sorted_75
};

std::string Scenario_to_string(Scenario s);


#endif