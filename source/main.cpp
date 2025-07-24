#include <calc.hpp>

#include <iostream>

int main(void) {
   std::string calc = "&1+(-1*(1-2))&";
  evaluate_all(&calc);

  if(std::regex_match(calc, std::regex("[0-9\\.\\-\\+]+"))) {
    std::cout << calc << std::endl;
  }
  else if (!std::regex_match(calc, std::regex("MATH ERROR"))) {
    std::cerr << "EXPRESSION ERROR: " << calc << std::endl;
  }

  
}