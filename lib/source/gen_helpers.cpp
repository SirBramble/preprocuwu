#include <gen_helpers.hpp>
#include <calc.hpp>

/****************************************************** String getter *******************************************************/

/**
 * @brief Read a file from the provided path, removes comments starting with '#' and returns the file as a string
 * 
 * @param path path to the file
 * @return Text from file without comments (std::string)
 */
std::string get_string_from_file(std::string path) {
  std::ifstream input(path);
  std::string result;
  
  while(input){
    std::string line;
    getline(input, line);

    // Ignore comment lines
    std::string line_no_comments;
    std::regex rx("#+.*");
    regex_replace(std::back_inserter(line_no_comments), line.begin(), line.end(), rx, " "); 
      
    result += line_no_comments+'\n';
    
  }
  input.close();

  if (result == "") {
    return "FILE FETCH FAILED";
  }
  else {
    return result;
  }
  
}

/****************************************************** VHDL specific *******************************************************/


/**
 * @brief Helper function to print passed number as a vhdl formatted 32-bit bitvector  
 * 
 * @param num number to be converted
 * @return hex formatted number (std::string) 
 */
std::string hex_print_bits(int num) {
  std::ostringstream oss;
  oss << "x\"" << std::setw(8) << std::setfill('0') << std::hex << std::nouppercase << (static_cast<unsigned int>(num)) << "\"";
  return oss.str();
}

/**
 * @brief Helper function to parse and return generic natural
 * 
 * @param name name of the generic
 * @return value of the generic 
 */
int get_generic_natural(std::string target, std::string name) {
  return rx_get_int(target, name + "[\\W]*:[\\W]*natural[\\W]*:= ([0-9]+)");
}

/**
 * @brief Helper function to parse and return generic integer
 * 
 * @param name name of the generic
 * @return value of the generic 
 */
int get_generic_integer(std::string target, std::string name) {
  return rx_get_int(target, name + "[\\W]*:[\\W]*integer[\\W]*:=[\\W]*([0-9]+)");
}

/****************************************************** Regex tag helper functions *******************************************************/

/**
 * @brief Helper function to insert a string into a target string, replacing a tag 
 * 
 * @param target_s pointer to target string
 * @param tag_s tag to be replaced
 * @param insert_s string to be inserted
 */
void replace_at_tag(std::string *target_s, std::string tag_s, std::string insert_s, bool single) {
  std::string result;
  std::string insert_indented_s;
  
  // get tag indentation
  std::string indentation;
  std::string tag_space_search = "\n(.*)"+tag_s;
  std::regex rxs(tag_space_search);
  std::smatch m;
  regex_search(*target_s, m, rxs);
  if(m.size()>1) {
    indentation = m[1];
  }
  
  // add indentation to insert string
  std::regex rx_indent("\n");
  regex_replace(std::back_inserter(insert_indented_s), insert_s.begin(), insert_s.end(), rx_indent, "\n"+indentation);

  // insert string at tag
  std::regex rx_tag(tag_s);

  if(single == false) {
    regex_replace(std::back_inserter(result), target_s->begin(), target_s->end(), rx_tag, insert_indented_s);
  }
  else {
    regex_replace(std::back_inserter(result), target_s->begin(), target_s->end(), rx_tag, insert_indented_s, std::regex_constants::format_first_only);
  }
  

  // Overwrite passed string
  target_s->clear();
  *target_s = result;
}

/**
 * @brief Helper function to insert a string into a target string, replacing a tag 
 * 
 * @param target_s pointer to target string
 * @param tag_s tag to be replaced
 * @param insert_s string to be inserted
 */
void replace_at_tag_no_indent(std::string *target_s, std::string tag_s, std::string insert_s, bool single) {
  std::string result;

  // insert string at tag
  std::regex rx_tag(tag_s);
  if(single == false) {
    regex_replace(std::back_inserter(result), target_s->begin(), target_s->end(), rx_tag, insert_s);
  }
  else {
    regex_replace(std::back_inserter(result), target_s->begin(), target_s->end(), rx_tag, insert_s, std::regex_constants::format_first_only);
  }

  // Overwrite passed string
  target_s->clear();
  *target_s = result;
}

/****************************************************** Regex looper *******************************************************/

/**
 * @brief Get the closing regex match to a set of open/close patterns
 * 
 * @param target_s target String
 * @param offset pointer to offset variable. Gets populated with the position of the search start.
 * @param openPattern pattern to match for opening brackets
 * @param closePattern pattern to match for closing brackets
 * @return regex match of closing pattern(std::smatch)
 */
std::smatch getClosingRegexMatch(const std::string* target_s, int *offset, const std::regex& openPattern, const std::regex& closePattern) {
    if (!target_s) return std::smatch();

    // Find the first opening match
    std::smatch firstOpen;
    size_t openPos = std::string::npos;

    std::regex_search(*target_s, firstOpen, openPattern);
    openPos = firstOpen.position(0);

    if (openPos == std::string::npos) return std::smatch();  // no opening match

    // Start scanning from right after first opening match
    size_t scanStart = openPos + firstOpen.length(0);
    int nesting = 1;
    std::smatch currentMatch;

    while (scanStart < target_s->length()) {
        std::smatch match;
        std::string remaining = target_s->substr(scanStart);

        std::smatch openMatch, closeMatch;
        bool foundOpen = std::regex_search(remaining, openMatch, openPattern);
        bool foundClose = std::regex_search(remaining, closeMatch, closePattern);

        if (!foundClose) break;

        size_t openIndex = foundOpen ? openMatch.position(0) : std::string::npos;
        size_t closeIndex = closeMatch.position(0);

        if (foundOpen && openIndex < closeIndex) {
            nesting++;
            scanStart += openIndex + openMatch.length(0);
        } else {
            nesting--;
            if (nesting == 0) {
                *offset = scanStart;
                return closeMatch;
            }
            scanStart += closeIndex + closeMatch.length(0);
        }
    }

    return std::smatch();  // no closing match found
}

/**
 * @brief Function to expand a single loop found in a target string
 * 
 * @param target_s target String
 * @param comment_start String signifying the start of a comment
 * @param comment_end String signifying the end of a comment
 * @return loop found (int)
 */
int expand_loop(std::string *target_s, const std::string comment_start, std::string comment_end) {
  std::string result = "";
  
  std::string loop_start_pattern_s = comment_start+"\\!LOOP[\\_\\$]*([\\w]*)\\_FOR\\_([0-9]+)\\_TO\\_([0-9]+)\\_START\\!"+comment_end+"\n?[ ]*";
  std::string loop_end_pattern_s = comment_start+"\\!LOOP_END!"+comment_end+"\n?";
  
  std::regex loop_start_pattern(loop_start_pattern_s, std::regex::optimize);
  std::regex loop_end_pattern(loop_end_pattern_s, std::regex::optimize);

  std::smatch m_start;
  int end_offset;
  std::smatch m_end = getClosingRegexMatch(target_s, &end_offset, loop_start_pattern, loop_end_pattern);

  bool found_loop = true;

  found_loop &= std::regex_search(*target_s, m_start, loop_start_pattern);
  found_loop &= !m_end.empty();

  if(!found_loop) {
    return -1;
  }
  else {
    std::string loop_s = target_s->substr(m_start.position(0)+m_start[0].length(), m_end.position(0)+end_offset-(m_start.position(0)+m_start[0].length()));
    int loop_s_length = loop_s.length();
    std::string itterator = "\\$"+ (m_start[1].str().empty() ? "i" : m_start[1].str());
    int num_lo = atoi(m_start[2].str().c_str());
    int num_hi = atoi(m_start[3].str().c_str());

    for(int i = num_lo; i <= num_hi; i++){
      std::string line = loop_s;
      replace_at_tag(&line, itterator, std::to_string(i));
      result += line;
    }

    target_s->replace(m_start.position(0), m_start[0].length()+loop_s_length+m_end[0].length(), result);

  }
  return 0;
}

/**
 * @brief Function to expand all loops found in a target string
 * 
 * @param target_s target String
 * @param comment_start String signifying the start of a comment
 * @param comment_end String signifying the end of a comment
 * @param max_rty Maximum expand iterations before function aborts
 * @return exit code (int)
 */
int expand_loop_all(std::string *target_s, const std::string comment_start, std::string comment_end, int max_rty) {
  print_status_counter("loops left: ", max_rty, true);
  for (int i = 0; i < max_rty; i++) {
    print_status_counter("loops left: ", max_rty-i);
    if (expand_loop(target_s, comment_start, comment_end) == -1) {
      print_status_counter("loops left: ", 0);
      return 0;
    }
  }

  return -1;
}


/****************************************************** Regex value grabbers *******************************************************/

/**
 * @brief Helper function to get string from first capture
 * 
 * @param target target to search
 * @param rx_search search expression
 * @return first capture of expression as std::string 
 */
std::string rx_get_string (std::string target, std::string rx_search) {
  std::regex rx(rx_search);
  std::smatch m;

  regex_search(target, m, rx);
  if(m.size()>1) {
    return m[1].str();
  }

  return "RX_FAILED";
}

/**
 * @brief Helper function to get integer from first capture
 * 
 * @param target target to search
 * @param rx_search search expression
 * @return first capture of expression as int 
 */
int rx_get_int (std::string target, std::string rx_search) {
  std::regex rx(rx_search);
  std::smatch m;

  regex_search(target, m, rx);
  if(m.size()>1) {
    return atoi(m[1].str().c_str());
  }

  return -1;
}


/****************************************************** String formatters *******************************************************/

/**
 * @brief Helper function to decapitalize all capitalized characters in a string
 * 
 * @param in 
 * @return std::string 
 */
std::string decapitalize (std::string in) {
  std::string result = in;

  if (result.size() <= 0) return "";

  for(size_t i = 0; i < result.size(); i++) {
    if((result.at(i) >= 'A') && (result.at(i) <= 'Z')) {
      result.at(i) += 'a'-'A';
    }
  }

  return result;
  
}

/**
 * @brief Helper function to capitalize all non-capitalized characters in a string
 * 
 * @param in 
 * @return std::string 
 */
std::string capitalize (std::string in) {
  std::string result = in;

  if (result.size() <= 0) return "";

  for(size_t i = 0; i < result.size(); i++) {
    if((result.at(i) >= 'a') && (result.at(i) <= 'z')) {
      result.at(i) -= 'a'-'A';
    }
  }

  return result;
  
}

/**
 * @brief Helper function to return a given amount of spaces
 * 
 * @param num 
 * @return std::string 
 */
std::string space(int num) {
  std::string space_s = "";

  if (num <= 0) return "";

  for (int i = 0; i < num; i++) {
    space_s += " ";
  }

  return space_s;
}

/**
 * @brief Helper function to return a given amount of delete characters
 * 
 * @param num 
 * @return std::string 
 */
std::string del(int num) {
  // std::string del_s = "";

  // if (num <= 0) return "";

  // for (int i = 0; i < num; i++) {
  //   del_s += "\b";
  // }

  // return del_s;
  return "\033["+ std::to_string(num) +"D\033[K";
  
}


/**
 * @brief Helper function to return centered string
 * 
 * @param msg string top be centered 
 * @param linewidth with of line in which to center
 * @return std::string 
 */

 std::string center(std::string msg, int linewidth) {
  int padding = (linewidth - msg.length())/2;
  padding = padding > 0 ? padding : 0;

  return space(padding) + msg + space(linewidth % 2 ? padding-1 : padding);
}

/**
 * @brief Helper function to return string with appended padding
 * 
 * @param num 
 * @param length total length of the expression
 * @return std::string 
 */
std::string pad_print_string(std::string in_s, int length, char align) {
  if (align == 'r')
  {
    return space(length-in_s.length()) + in_s;
  }
  
  return in_s + space(length-in_s.length());
}

/**
 * @brief Helper function to return passed number as string with appended padding
 * 
 * @param num number to be converted
 * @param length total length of the expression
 * @return std::string 
 */
std::string pad_print_int(int num, int length, char align) {
  if (align == 'r')
  {
    return space(length-std::to_string(num).length()) + std::to_string(num);
  }

  return std::to_string(num) + space(length-std::to_string(num).length());
  
  
}


/****************************************************** Output helpers *******************************************************/



void print_status_counter(std::string text, int num, bool first) {

  static int times_called = 0;
  static int max_size = 0;
  // Add static message set on first flag

  if (first) {  // first print (initial text print)
      max_size = std::to_string(num).length();

      std::cout << "\033[34m"+text+"\033[35m" + pad_print_int(num,max_size) + "\033[0m" << std::flush;
  }
  else if(num > 0 && times_called == 20) {  // intermediate print (delete only number)
    
    times_called = 0;

    moveCursorLeft(max_size);
    std::cout << "\033[35m" + pad_print_int(num,max_size) + "\033[0m" << std::flush;
  }
  else if(num <= 0) { // final print (cleanup)
    std::cout << del(max_size+text.length()) << std::flush;
  }
  
  times_called++;

}


void moveCursorLeft(int n) {
  std::cout << "\033[" << n << "D" << std::flush;
}