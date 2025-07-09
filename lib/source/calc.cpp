#include <calc.hpp>
#include <math.h>

#include <iostream>

double calculate (std::string a_s, std::string b_s, std::string op_s);
void format_result(std::string *target_s);

void replace_var(std::string *target_s, std::string exp_s, std::string val_s) {
  std::regex exp(exp_s);
  std::smatch m;
  *target_s = std::regex_replace(*target_s, exp, val_s, std::regex_constants::match_default);
}

bool evaluate_op(std::string *target_s, std::string exp_s){
  std::regex exp (exp_s);
  std::smatch m;
  std::regex_search (*target_s, m, exp, std::regex_constants::match_any);
  //std::cout << "string object with " << m.size() << " matches\n";

  double result;

  if (m.size() > 3){

    result = calculate(m[1].str(), m[3].str(), m[2].str());
    std::stringstream result_s;
    if ((result > 0.0) && (m[1].str().find("-") != std::string::npos)) {
      result_s << "+";
    }
    result_s << std::fixed << std::setprecision(17) << result;
    *target_s = std::regex_replace (*target_s, exp, result_s.str() , std::regex_constants::format_first_only);

    return true;
  }
  else if (m.size() > 2){

    result = calculate(m[2].str(), "0", m[1].str()); 
    std::stringstream result_s;
    result_s << std::fixed << std::setprecision(17) << result;
    *target_s = std::regex_replace (*target_s, exp, result_s.str(), std::regex_constants::format_first_only);

    return true;
  }
  else {
    return false;
  }
}

void evaluate(std::string *target_s) {

  replace_var(target_s, "\\$pi", "3.1415926535897932384626433832795028841971693993751058209749445923078164062");

  if(std::regex_search(*target_s, std::regex("inf"))) {
    std::cerr << "MATH ERROR" << std::endl;
    *target_s = "MATH ERROR";
    return;
  }
  std::regex exp("([\\(]+)\\W*([^\\(\\)]+)\\W*([\\)]+)");
  std::smatch m;
  std::regex_search (*target_s, m, exp, std::regex_constants::match_any);

  if(m.size() > 3) {
    std::string temp = m[2].str();
    //std::cout << "temp before: " << temp << std::endl;
    evaluate(&temp);
    //std::cout << "temp after: " << temp << std::endl;
    //std::cout << "target before: " << *target_s << std::endl;
    target_s->replace(m.position(2)-1, m.length(2)+2, temp);
    #if DEBUG == 1
    std::cout << *target_s << std::endl;
    #endif
    evaluate(target_s);
  }
  if (evaluate_op(target_s, "([sincotaqr]+)[ ]*([0-9\\.]+)")) {
    #if DEBUG == 1
    std::cout << *target_s << std::endl;
    #endif
    evaluate(target_s);
  }
  else if (evaluate_op(target_s, "([0-9\\.\\-]+)[ ]*([\\^]+)[ ]*([0-9\\.\\-]+)")) {
    #if DEBUG == 1
    std::cout << *target_s << std::endl;
    #endif
    evaluate(target_s);
  }
  else if (evaluate_op(target_s, "([0-9\\.\\-]+)[ ]*([\\/\\*]+)[ ]*([0-9\\.\\-]+)")) {
    #if DEBUG == 1
    std::cout << *target_s << std::endl;
    #endif
    evaluate(target_s);
  }
  else if (evaluate_op(target_s, "([0-9\\.\\-]+)[ ]*([\\+\\-]+)[ ]*([0-9\\.\\-]+)")) {
    #if DEBUG == 1
    std::cout << *target_s << std::endl;
    #endif
    evaluate(target_s);
  }
  else {
    return;
  }

}

std::string evaluate_all(std::string *target_s) {
  std::regex exp("\\&([^\\&]+)\\&");
  std::smatch m;

  while(std::regex_search (*target_s, m, exp, std::regex_constants::match_any)) {

    if(m.size() > 1) {
      std::string temp = m[1].str();
      evaluate(&temp);
      target_s->replace(m.position(1)-1, m.length(1)+2, temp);
      #if DEBUG == 1
      std::cout << *target_s << std::endl;
      #endif
    }
    else {
      break;
    }
  }

  format_result(target_s);

  return *target_s;
  
}

void format_result(std::string *target_s) {
  std::regex exp("\\(\\%([\\.i]+)([0-9]*)([a-zA-Z]*)\\)([0-9\\.]+)");
  std::smatch m;

  while(std::regex_search (*target_s, m, exp, std::regex_constants::match_any)) {

    if(m.size() > 1) {
      if(m[1].str().find("i") != std::string::npos) {
        std::string val_s = std::to_string((int)std::round(stod(m[4].str())));
        //*target_s = std::regex_replace(*target_s, exp, val_s, std::regex_constants::match_default);
        target_s->replace(m.position(1)-2, m[0].length(), val_s);
      }
    }
    else {
      break;
    }
  }

}

double calculate (std::string a_s, std::string b_s, std::string op_s) {
  
  double a = 0.0;
  double b = 0.0;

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
    std::cerr << "Calc failed: a: " << a << "\tb: " << b << "\top: " << op_s;
    return 0.0;
  }
}