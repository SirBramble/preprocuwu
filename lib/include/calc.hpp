#ifndef __cal_hpp__
#define __calc_hpp__

#include <string>
#include <regex>
#include <iomanip>
#include <sstream>

#ifndef DEBUG
#define DEBUG 0
#endif

#define NEGATIVE_ASCII 'm'

void evaluate(std::string *target_s);
std::string evaluate_all(std::string *target_s);

#endif //__calc_hpp__