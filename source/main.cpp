#include <calc.hpp>
#include <gen_helpers.hpp>
#include <iostream>
#include <fstream>

#include <chrono>
#include <thread>

int main(int argc, char *argv[]) {
  
  if (argc <= 2) {
    std::cerr << "ERROR: Please pass input and output path" << std::endl;
    return EXIT_FAILURE;
  }
  
  std::string input = get_string_from_file(argv[1]);

  expand_loop_all(&input, 100000);
  evaluate_all(&input);

  std::ofstream output(argv[2]);
  output << input;
  output.close();
  
}