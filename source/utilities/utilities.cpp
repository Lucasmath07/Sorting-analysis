
#include "utilities.hpp"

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