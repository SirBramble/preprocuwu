#ifndef __gen_helpers_hpp__
#define __gen_helpers_hpp__

#include <cstddef>
#include <string>

#define DEFAULT_MAX_LOOP_RTY 10000

#define STATUS_COUNTER_UPDATE_INTERVAL 20

/** String getter */
std::string get_string_from_file(const std::string& path);

/** VHDL specific functions */
std::string hex_print_bits(int num);
int get_generic_natural(const std::string& target_s, const std::string& name_s);
int get_generic_integer(const std::string& target_s, const std::string& name_s);

/** Regex tag helper functions */
void replace_at_tag(std::string *target_s, const std::string& tag_s, std::string insert_s, bool single = false);
void replace_at_tag_no_indent(std::string *target_s, const std::string& tag_s, const std::string& insert_s, bool single = false);

/** Regex looper function */
int expand_loop(std::string *target_s, const std::string& comment_start_s=R"(\<\!\-\-)", const std::string& comment_end_s=R"(\-\-\>)");
int expand_loop_all(std::string *target_s, const std::string& comment_start_s=R"(\<\!\-\-)", const std::string& comment_end_s=R"(\-\-\>)", int max_rty = DEFAULT_MAX_LOOP_RTY);

/** Regex value grabber shorthand functions */
std::string rx_get_string (const std::string& target_s, const std::string& rx_search_s);
int rx_get_int (const std::string& target_s, const std::string& rx_search_s);

/** String formatting helpers */
std::string decapitalize (std::string input_s);
std::string capitalize (std::string input_s);
std::string space(int num);
std::string del(int num);
std::string center(const std::string& msg_s, int linewidth);
std::string pad_print_string(const std::string& input_s, int length, char align = 'l');
std::string pad_print_int(int num, int length, char align = 'l');

/** Output helpers */
void print_status_counter(const std::string& text, size_t num, bool first = false);
void moveCursorLeft(int n);




#endif // __gen_helpers_hpp__
