#ifndef __calc_hpp__
#define __calc_hpp__

#include <string>

#ifndef DEBUG
#define DEBUG 0
#endif

#ifndef CALC_PRECISION
#define CALC_PRECISION 17
#endif

#define NEGATIVE_ASCII ' ' // Use SPACE as all SPACE-chars are removed prior to evaluation

void evaluate(std::string *target_s);
std::string evaluate_all(std::string *target_s);

#endif //__calc_hpp__
