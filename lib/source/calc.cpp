#include <calc.hpp>
#include <gen_helpers.hpp>

#include <iostream>
#include <regex>
#include <iomanip>
#include <sstream>
#include <cmath>
#include <string>


double calculate (std::string a_s, std::string b_s, const std::string& op_s);
void format_result(std::string *target_s);

void replace_var(std::string *target_s, const std::string& var_s, const std::string& val_s) {

  size_t found_pos = target_s->find(var_s);

  while (found_pos != std::string::npos) {
    target_s->replace(found_pos, var_s.length(), val_s);
    found_pos = target_s->find(var_s);
  }
}

bool evaluate_op(std::string *target_s, const std::string& exp_s){
  const std::regex exp (exp_s);
  std::smatch match;
  std::regex_search (*target_s, match, exp, std::regex_constants::match_any);

  double result = 0.0;

  if (match.size() > 3){
    result = calculate(match[1].str(), match[3].str(), match[2].str());
  }
  else if (match.size() > 2){
    if (match[1].str() == "hex") {
      result = std::stoi(match[2].str());
    }
    else {
      result = calculate(match[2].str(), "0", match[1].str());
    }
  }
  else {
    return false;
  }

  std::stringstream result_s;
  if(result < 0.0) {
    result_s << NEGATIVE_ASCII << std::fixed << std::setprecision(CALC_PRECISION) << -result;
  } else {
    result_s << std::fixed << std::setprecision(CALC_PRECISION) << result;
  }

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
    std::cerr << "MATH ERROR" << '\n';
    *target_s = "MATH ERROR";
    return;
  }
  std::regex exp(R"(([\(]+)[^\w\-]*([^\(\)]+)([\)]+))");
  std::smatch match;
  std::regex_search (*target_s, match, exp, std::regex_constants::match_any);

  if(match.size() > 3) {
    std::string temp = match[2].str();
    #if DEBUG == 1
    std::cout << "temp before: " << temp << std::endl;
    #endif
    evaluate(&temp);
    target_s->replace(match.position(2)-1, match.length(2)+2, temp);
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
  else if (evaluate_op(target_s, "(["+num_capture_c+R"(]+)([\/\%\*]+)([)"+num_capture_c+"]+)")) {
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
  const std::regex exp(R"(\&([^\&]+)\&)", std::regex::optimize);
  std::smatch match;

  size_t scanStart = 0;

  const std::string calculating_s = "\033[36mCalculating: \033[0m";
  

  std::cout << calculating_s;
  print_status_counter("Chars remaining: ", target_s->length(),true);

  // Replace constants
  replace_var(target_s, "$pi", "3.1415926535897932384626433832795028841971693993751058209749445923078164062");

  // Run evaluation
  while(scanStart < target_s->length()) {

    print_status_counter("Chars remaining: ", target_s->length()-scanStart, false);

    std::string remaining = target_s->substr(scanStart);
    std::regex_search (remaining, match, exp, std::regex_constants::match_any);

    if(match.size() > 1) {
      std::string temp = match[1].str();  // expression to be evaluated

      replace_var(&temp, " ", ""); // remove spaces
      evaluate(&temp);

      // reinsert possible negative char
      size_t negative_pos = temp.find(NEGATIVE_ASCII);
      if(negative_pos != std::string::npos) {
        temp.replace(negative_pos, 1, "-");
      }

      // Report errors and continue
      if(std::regex_match(temp, std::regex(R"([^0-9\.\-\+]+)", std::regex::optimize))) {
        std::cerr << "EXPRESSION ERROR: " << match[1].str() << "=>" << temp << '\n';
      }
      else if (temp.find("MATH ERROR") != std::string::npos) {
        std::cerr << "MATH ERROR: " << match[1].str() << "=>" << temp << '\n';
      }

      // Replace in target
      target_s->replace(match.position(0)+scanStart, match.length(0), temp);
      scanStart = match.position(0) + temp.length();
      #if DEBUG == 1
      std::cout << *target_s << std::endl;
      #endif
    }
    else {
      break;
    }
  }

  print_status_counter("Chars remaining: ", 0, false);
  //std::cout << del((int)calculating_s.length()) << std::flush;
  std::cout << del(13);

  const std::string formatting_s = "\033[36mFormatting: \033[0m";

  std::cout << formatting_s;
  format_result(target_s);
  //std::cout << del((int)formatting_s.length());
  std::cout << del(12);
  return *target_s;

}

void format_result(std::string *target_s) {
  const std::regex exp(R"(\(\%([ic\.]+)([0-9]*)([a-zA-Z]*)\)([\-0-9\.]+))", std::regex::optimize);
  std::smatch match;

  size_t scanStart = 0;

  print_status_counter("Chars remaining: ", target_s->length(),true);

  while(scanStart < target_s->length()) {

    print_status_counter("Chars remaining: ", target_s->length()-scanStart, false);

    std::string remaining = target_s->substr(scanStart);
    std::regex_search (remaining, match, exp, std::regex_constants::match_any);

    if(match.size() > 1) {
      if(match[1].str().find('i') != std::string::npos) {
        std::string val_s = std::to_string((int)std::round(stod(match[4].str())));
        target_s->replace(match.position(0)+scanStart, match.length(0), val_s);
        scanStart = match.position(0) + val_s.length();
      }
      else if(match[1].str().find("c") != std::string::npos) {
        std::string val_s;
        val_s = (char)std::round(stod(match[4].str()));
        target_s->replace(match.position(0)+scanStart, match.length(0), val_s);
        scanStart = match.position(0) + val_s.length();
      }
      else if(match[1].str().find(".") != std::string::npos) {
        if(match[3].str().find("f") != std::string::npos) {
          std::stringstream val_s;
          val_s << std::fixed << std::setprecision(atoi(match[2].str().c_str())) << stod(match[4].str());
          target_s->replace(match.position(0)+scanStart, match.length(0), val_s.str());
          scanStart = match.position(0) + val_s.str().length();
        }
        if(match[3].str().find('h') != std::string::npos) {
          std::stringstream val_s;
          val_s << std::setw(atoi(match[2].str().c_str())) << std::setfill('0') << std::hex << std::nouppercase << (static_cast<unsigned int>(std::round(stod(match[4].str()))));
          target_s->replace(match.position(0)+scanStart, match.length(0), val_s.str());
          scanStart = match.position(0) + val_s.str().length();
        }
      }

    }
    else {
      break;
    }
  }

  print_status_counter("Chars remaining: ", 0, false);

}

double calculate (std::string a_s, std::string b_s, const std::string& op_s) {

  double a_num = 0.0;
  double b_num = 0.0;

  double result = 0.0;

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


  if (a_s.find('.') != std::string::npos) {
    a_num = std::stod(a_s);
  } else {
    a_num = (double) atoi(a_s.c_str());
  }

  if (b_s.find('.') != std::string::npos) {
    b_num = std::stod(b_s);
  } else {
    b_num = (double) atoi(b_s.c_str());
  }

  if (op_s == "+"){
    result = a_num + b_num;
  }
  else if (op_s == "-") {
    result = a_num - b_num;
  }
  else if (op_s == "*") {
    result = a_num * b_num;
  }
  else if (op_s == "%") {
    result = (double)((int)a_num % (int)b_num);
  }
  else if (op_s == "/") {
    result = a_num / b_num;
  }
  else if (op_s == "^") {
    result = pow(a_num, b_num);
  }
  else if (op_s == "sqrt") {
    result = sqrt(a_num);
  }
  else if (op_s == "sin") {
    result = sin(a_num);
  }
  else if (op_s == "cos") {
    result = cos(a_num);
  }
  else if (op_s == "tan") {
    result = tan(a_num);
  }
  else {
    std::cerr << "Calc failed: a: " << a_num << "\tb: " << b_num << "\top: " << op_s << '\n';
    result = 0.0;
  }

  return result;
}
