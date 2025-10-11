
#include "utilities.hpp"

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