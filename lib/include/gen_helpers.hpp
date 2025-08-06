#ifndef __gen_helpers_hpp__
#define __gen_helpers_hpp__

#include <regex>
#include <sstream>
#include <iomanip>
#include <fstream>
#include <iostream>

/** String getter */
std::string get_string_from_file(std::string path);

/** VHDL specific functions */
std::string hex_print_bits(int num);
int get_generic_natural(std::string target, std::string name);
int get_generic_integer(std::string target, std::string name);

/** Regex tag helper functions */
void replace_at_tag(std::string *target_s, std::string tag_s, std::string insert_s, bool single = false);
void replace_at_tag_no_indent(std::string *target_s, std::string tag_s, std::string insert_s, bool single = false);

/** Regex looper function */
int expand_loop(std::string *target_s, const std::string comment_start="\\<\\!\\-\\-", std::string comment_end="\\-\\-\\>");
int expand_loop_all(std::string *target_s, const std::string comment_start="\\<\\!\\-\\-", std::string comment_end="\\-\\-\\>", int max_rty = 10000);

/** Regex value grabber shorthand functions */
std::string rx_get_string (std::string target, std::string rx_search);
int rx_get_int (std::string target, std::string rx_search);

/** String formatting helpers */
std::string decapitalize (std::string in);
std::string capitalize (std::string in);
std::string space(int num);
std::string del(int num);
std::string center(std::string msg, int linewidth);
std::string pad_print_string(std::string in_s, int length, char align = 'l');
std::string pad_print_int(int num, int length, char align = 'l');

/** Output helpers */
void print_status_counter(std::string text, int num, bool first = false);
void moveCursorLeft(int n);




#endif // __gen_helpers_hpp__