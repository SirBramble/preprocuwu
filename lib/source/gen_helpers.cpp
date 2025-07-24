#include <gen_helpers.hpp>
#include <calc.hpp>

/****************************************************** String getter *******************************************************/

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
int expand_loop(std::string *target_s) {
  std::string result = "";

  int num_lo = 0;
  int num_hi = 0;
  std::string loop_s = "";

  std::regex rx("\\<\\!\\-\\-\\!LOOP\\_FOR\\_([0-9]+)\\_TO\\_([0-9]+)\\_START\\!\\-\\-\\>\n[ ]*([\\s\\S]*?)\\<\\!\\-\\-\\!LOOP\\_END\\!\\-\\-\\>");
  std::smatch m;

  regex_search(*target_s, m, rx);

  if (m.size() > 3) {
    num_lo = atoi(m[1].str().c_str());
    num_hi = atoi(m[2].str().c_str());
    loop_s = m[3].str();
    for (int i = 0; i < 10; i++) {
      std::cout << (int) loop_s.substr(0, 10)[i] << " ";
    }
    std::cout << std::endl;
    
  }
  else {
    return -1;
  }

  for(int i = num_lo; i <= num_hi; i++){
    std::string line = loop_s;
    replace_at_tag(&line, "\\$i", std::to_string(i));
    evaluate_all(&line);
    result += line;
  }

  replace_at_tag_no_indent(target_s, "\\<\\!\\-\\-\\!LOOP\\_FOR\\_([0-9]+)\\_TO\\_([0-9]+)\\_START\\!\\-\\-\\>([\\s\\S]*?)\\<\\!\\-\\-\\!LOOP\\_END\\!\\-\\-\\>", result, true);
  
  return 0;
}

int expand_loop_all(std::string *target_s, int max_rty) {
  for (int i = 0; i < max_rty; i++) {
    if (expand_loop(target_s) == -1) {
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

