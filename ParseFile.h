#ifndef PARSE_FILE
#define PARSE_FILE

#include <iostream>
#include <algorithm>
#include <cctype>
#include <string>
#include <sstream>
#include <vector>
#include <regex>

class ParseFile {
	public:
		static std::string trim(std::string str) {
			std::string newStr;
			for (auto& i : str) {
				if (i != ' ' || i != '\t' || i != '\n' || i != '\v' || i != '\f' || i != '\r') {
					newStr += i;
				}
			}
			return newStr;
		}

		/*
		 *  Define : Break a string into a vector by delimiter
		 *  Ex. ¡uTech TA 250¡v and delimiter is white space -> ¡uTech¡v¡B¡uTA¡v¡B¡u250¡v
		 */
		static std::vector<std::string> splitString(std::string line, char delimiter) {

			// declaring vector to store the string after split
			std::vector<std::string> vector;
			std::stringstream linestream(line);

			while (linestream.good()) {
				std::string substr;
				getline(linestream, substr, delimiter);
				
				// Defining a regular expression.
				std::regex r("\\s+");

				// Using the regular expression to remove white spaces.
				substr = std::regex_replace(substr, r, "");

				// Using the isWhitespace function we created.
				vector.push_back(substr);
			}
			return vector;
		}
};

#endif /* PARSE_FILE */