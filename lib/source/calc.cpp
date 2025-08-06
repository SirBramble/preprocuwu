#include <calc.hpp>
#include <math.h>
#include <ctime>
#include <gen_helpers.hpp>

#include <iostream>

double calculate (std::string a_s, std::string b_s, std::string op_s);
void format_result(std::string *target_s);

void replace_var(std::string *target_s, std::string exp_s, std::string val_s) {
  //std::regex exp(exp_s);
  //std::smatch m;
  //*target_s = std::regex_replace(*target_s, exp, val_s, std::regex_constants::match_default);

  size_t found_pos = target_s->find(exp_s);

  while (found_pos != std::string::npos) {
    target_s->replace(found_pos, exp_s.length(), val_s);
    found_pos = target_s->find(exp_s);
  }
}

bool evaluate_op(std::string *target_s, const std::string exp_s){
  const std::regex exp (exp_s);
  std::smatch m;
  std::regex_search (*target_s, m, exp, std::regex_constants::match_any);
  //std::cout << "string object with " << m.size() << " matches\n";

  double result;

  if (m.size() > 3){
    result = calculate(m[1].str(), m[3].str(), m[2].str());
  }
  else if (m.size() > 2){
    if (m[1].str() == "hex") {
      result = std::stoi(m[2].str());
    }
    else {
      result = calculate(m[2].str(), "0", m[1].str());
    }
    
  }
  else {
    return false;
  }

  std::stringstream result_s;
  if(result < 0.0) result_s << NEGATIVE_ASCII << std::fixed << std::setprecision(17) << -result;
  else result_s << std::fixed << std::setprecision(17) << result;
  *target_s = std::regex_replace (*target_s, exp, result_s.str(), std::regex_constants::format_first_only);

  return true;
}

void evaluate(std::string *target_s) {

  std::string num_capture_c = "0-9\\.";
  num_capture_c.push_back(NEGATIVE_ASCII);
  #if DEBUG == 1
  std::cout << num_capture_c << std::endl;
  #endif

  if(target_s->find("inf") != std::string::npos) {
    std::cerr << "MATH ERROR" << std::endl;
    *target_s = "MATH ERROR";
    return;
  }
  std::regex exp("([\\(]+)[^\\w\\-]*([^\\(\\)]+)([\\)]+)");
  std::smatch m;
  std::regex_search (*target_s, m, exp, std::regex_constants::match_any);

  if(m.size() > 3) {
    std::string temp = m[2].str();
    #if DEBUG == 1
    std::cout << "temp before: " << temp << std::endl;
    #endif
    evaluate(&temp);
    //std::cout << "temp after: " << temp << std::endl;
    //std::cout << "target before: " << *target_s << std::endl;
    target_s->replace(m.position(2)-1, m.length(2)+2, temp);
    #if DEBUG == 1
    std::cout << *target_s << std::endl;
    #endif
    evaluate(target_s);
  }
  if (evaluate_op(target_s, "([hexsincotaqr]+)(["+num_capture_c+"]+)")) {
    #if DEBUG == 1
    std::cout << "match sincos: " << *target_s << std::endl;
    #endif
    evaluate(target_s);
  }
  else if (evaluate_op(target_s, "(["+num_capture_c+"]+)([\\^]+)(["+num_capture_c+"]+)")) {
    #if DEBUG == 1
    std::cout << "match pow: " << *target_s << std::endl;
    #endif
    evaluate(target_s);
  }
  else if (evaluate_op(target_s, "(["+num_capture_c+"]+)([\\/\\*]+)(["+num_capture_c+"]+)")) {
    #if DEBUG == 1
    std::cout << "match multdiv: " << *target_s << std::endl;
    #endif
    evaluate(target_s);
  }
  else if (evaluate_op(target_s, "(["+num_capture_c+"]+)([\\+\\-]+)(["+num_capture_c+"]+)")) {
    #if DEBUG == 1
    std::cout << "match addsub: " << *target_s << std::endl;
    #endif
    evaluate(target_s);
  }
  else {
    #if DEBUG == 1
    std::cout << "match none: " << *target_s << std::endl;
    #endif
    // Convert '-' of single negative numbers 
    if(target_s->find('-') != std::string::npos) {
      target_s->replace(target_s->find('-'), 1, std::string(1,NEGATIVE_ASCII));
    }
    // Edge case for multi minus
    if(target_s->find(std::string(1,NEGATIVE_ASCII)+std::string(1,NEGATIVE_ASCII)) != std::string::npos) {
      target_s->replace(target_s->find(std::string(1,NEGATIVE_ASCII)+std::string(1,NEGATIVE_ASCII)), 2, "");
    }
    return;
  }

}

std::string evaluate_all(std::string *target_s) {
  const std::regex exp("\\&([^\\&]+)\\&", std::regex::optimize);
  std::smatch m;

  time_t before, after;

  size_t scanStart = 0;
  time(&before);
  std::cout << "\033[36mCalculating: \033[0m"; 
  print_status_counter("Chars remaining: ", target_s->length(),true);

  // Replace constants
  replace_var(target_s, "\\$pi", "3.1415926535897932384626433832795028841971693993751058209749445923078164062");

  while(scanStart < target_s->length()) {

    print_status_counter("Chars remaining: ", target_s->length()-scanStart, false);

    std::string remaining = target_s->substr(scanStart);
    std::regex_search (remaining, m, exp, std::regex_constants::match_any);

    if(m.size() > 1) {
      std::string temp = m[1].str();

      replace_var(&temp, " ", ""); // remove spaces
      evaluate(&temp);

      size_t negative_pos = temp.find(NEGATIVE_ASCII);
      if(negative_pos != std::string::npos) {
        temp.replace(negative_pos, 1, "-");
      }
      #if DEBUG == 1
      if(std::regex_match(temp, std::regex("[0-9\\.\\-\\+]+"))) {
        std::cout << temp << std::endl;
      }
      else if (!std::regex_match(temp, std::regex("MATH ERROR"))) {
        std::cerr << "EXPRESSION ERROR: " << temp << std::endl;
      }
      #endif
      target_s->replace(m.position(0)+scanStart, m.length(0), temp);
      scanStart = m.position(0) + temp.length();
      #if DEBUG == 1
      std::cout << *target_s << std::endl;
      #endif
    }
    else {
      break;
    }
  }

  print_status_counter("Chars remaining: ", 0, false);
  std::cout << del(13) << std::flush;

  std::cout << "\033[36mFormatting: \033[0m"; 
  format_result(target_s); time(&after);
  std::cout << del(12); //<< "format result end evaluate_all after " << after-before << std::endl;

  return *target_s;
  
}

void format_result(std::string *target_s) {
  const std::regex exp("\\(\\%([i\\.]+)([0-9]*)([a-zA-Z]*)\\)([\\-0-9\\.]+)", std::regex::optimize);
  std::smatch m;

  size_t scanStart = 0;

  print_status_counter("Chars remaining: ", target_s->length(),true);

  while(scanStart < target_s->length()) {

    print_status_counter("Chars remaining: ", target_s->length()-scanStart, false);

    std::string remaining = target_s->substr(scanStart);
    std::regex_search (remaining, m, exp, std::regex_constants::match_any);

    if(m.size() > 1) {
      if(m[1].str().find("i") != std::string::npos) {
        std::string val_s = std::to_string((int)std::round(stod(m[4].str())));
        target_s->replace(m.position(0)+scanStart, m.length(0), val_s);
        scanStart = m.position(0) + val_s.length();
      }
      else if(m[1].str().find(".") != std::string::npos) {
        if(m[3].str().find("f") != std::string::npos) {
          std::stringstream val_s;
          val_s << std::fixed << std::setprecision(atoi(m[2].str().c_str())) << stod(m[4].str());
          target_s->replace(m.position(0)+scanStart, m.length(0), val_s.str());
          scanStart = m.position(0) + val_s.str().length();
        }
        if(m[3].str().find("h") != std::string::npos) {
          std::stringstream val_s;
          val_s << std::setw(atoi(m[2].str().c_str())) << std::setfill('0') << std::hex << std::nouppercase << (static_cast<unsigned int>(std::round(stod(m[4].str()))));
          target_s->replace(m.position(0)+scanStart, m.length(0), val_s.str());
          scanStart = m.position(0) + val_s.str().length();
        }
      }
      
    }
    else {
      break;
    }
  }

  print_status_counter("Chars remaining: ", 0, false);

}

double calculate (std::string a_s, std::string b_s, std::string op_s) {
  
  double a = 0.0;
  double b = 0.0;

  // Negative Number
  if (a_s.find(NEGATIVE_ASCII) != std::string::npos) {
    #if DEBUG == 1
    std::cout << "a_s negative: " << a_s << std::endl;
    #endif
    a_s.replace(a_s.find(NEGATIVE_ASCII), 1, "-");
  }
  
  if (b_s.find(NEGATIVE_ASCII) != std::string::npos) {
    #if DEBUG == 1
    std::cout << "b_s negative: " <<  b_s << std::endl;
    #endif
    b_s.replace(b_s.find(NEGATIVE_ASCII), 1, "-");
  }


  if (a_s.find(".") != std::string::npos) a = std::stod(a_s);
  else a = (double) atoi(a_s.c_str());
  
  if (b_s.find(".") != std::string::npos) b = std::stod(b_s);
  else b = (double) atoi(b_s.c_str());
  
  if (op_s == "+"){
    return a + b;
  }
  else if (op_s == "-") {
    return a - b;
  }
  else if (op_s == "*") {
    return a * b;
  }
  else if (op_s == "/") {
    return a / b;
  }
  else if (op_s == "^") {
    return pow(a, b);
  }
  else if (op_s == "sqrt") {
    return sqrt(a);
  }
  else if (op_s == "sin") {
    return sin(a);
  }
  else if (op_s == "cos") {
    return cos(a);
  }
  else if (op_s == "tan") {
    return tan(a);
  }
  else {
    std::cerr << "Calc failed: a: " << a << "\tb: " << b << "\top: " << op_s << std::endl;
    return 0.0;
  }
}