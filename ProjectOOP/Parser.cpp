#include "Parser.h"

#include <sstream>
#include <iterator>

#include "Utils.h"

Parser::Parser() : numOfTokens(0) {}

Parser::Parser(int num) : numOfTokens(num) {}

Parser::~Parser() {}

void Parser::parseTokens(std::string& line, bool piped) {
	normalizeRedirectionSpaces(line);
	std::stringstream ss(line);
	std::string str;
	
	std::string comName = line.substr(0, line.find_first_of(" \t"));
	if (comName == "time" || comName == "date") {
		ss >> str;
		tokens.push_back(str);
	}
	else {
		for (int i = 0; i < numOfTokens - 1; i++) {
			ss >> str;
			if (str.empty()) break;
			tokens.push_back(str);
		}
	}
	
	if (!ss.eof()) {
		std::getline(ss, str);
		/*eraseWhites(str);*/
		trim(str);
		tokens.push_back(parseArgument(str));
		parseRedirection(str);
	}
	else tokens.push_back("");
}

void Parser::normalizeRedirectionSpaces(std::string& line) {
	bool insideQuotes = false;
	for (size_t i = 0; i < line.length(); i++) {
		if (line[i] == '"') insideQuotes = !insideQuotes;

		if ((line[i] == '<' || line[i] == '>') && !insideQuotes) {
			// If it has '>>', process it as whole
			bool doubleArrow = (line[i] == '>' && i + 1 < line.length() && line[i + 1] == '>');

			// 1. Insert one space if no whitespace is available before redirection sign
			if (i > 0 && line[i - 1] != ' ' && line[i - 1] != '\t') {
				line.insert(i, " ");
				i++; // move index after inserting
			}

			// 2. Skip '>>', if double
			if (doubleArrow) i++;

			// 3. Delete all whitespaces after redir sign
			size_t j = i + 1;
			while (j < line.length() && (line[j] == ' ' || line[j] == '\t'))
				line.erase(j, 1);
		}
	}
}


std::string Parser::parseArgument(std::string& line) {
	std::string arg;

	if (!line.empty()) {
		if (line[0] == '"') {
			arg = line.substr(0, line.find_first_of('"', 1) + 1);
			line.erase(0, line.find_first_of('"', 1) + 1); // ovde mozda bolje: line.erase(0, arg.length());
			/*eraseWhites(line);*/
			trim(line);
		}
		else if (txtFormat(line.substr(0, line.find_first_of(" \t\n\v")))) {
			arg = line.substr(0, line.find_first_of(" \t\n\v"));
			line.erase(0, line.find_first_of(" \t\n\v"));
			/*eraseWhites(line);*/
			trim(line);
		}
	}
	return arg;
}

void Parser::parseRedirection(std::string& line) {
	if (line.empty() || line.length() < 2) return;

	// Extract up to two redirection tokens (<in, >out, >>out)
	for (int i = 0; i < 2; i++) {
		eraseWhites(line);
		if (line.empty()) break;

		if (line[0] == '<' || line[0] == '>') {
			// Handle '>>' case
			size_t tokenEnd;
			if (line[0] == '>' && line.size() > 1 && line[1] == '>') {
				tokenEnd = line.find_first_of(" \t\n\v", 2);
			}
			else {
				tokenEnd = line.find_first_of(" \t\n\v", 1);
			}

			if (tokenEnd == std::string::npos) tokenEnd = line.length();

			redirTokens[i] = line.substr(0, tokenEnd);
			line.erase(0, tokenEnd);
			eraseWhites(line);
		}
	}
}