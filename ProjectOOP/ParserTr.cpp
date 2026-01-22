#include "ParserTr.h"

#include "Utils.h"

#include <sstream>

void ParserTr::parseTokens(std::string& line, bool piped) {
	normalizeRedirectionSpaces(line);
	std::stringstream ss(line);
	std::string str;

	// Command name token
	ss >> str;
	tokens.push_back(str);

	// Argument, what and with tokens
	// tr [argument] what [with]
	// <=>
	// tr [file] what [with]
	
	std::getline(ss, str);
	//eraseWhites(str);
	trim(str);
	if (!piped) tokens.push_back(parseArgument(str));
	else tokens.push_back("");
	//eraseWhites(str);
	trim(str);
	std::array<std::string ,2> tok = parseWhatWith(str);
	tokens.push_back(tok[0]);
	tokens.push_back(tok[1]);
	//eraseWhites(str);
	trim(str);
	parseRedirection(str);
}

//std::string ParserTr::parseArgument(std::string& line) {
//	std::string arg;
//	if (!line.empty() && line[0] != '"') {
//		std::string str = line.substr(0, line.find_first_of(" \t\n\v"));
//		if (txtFormat(str)) {
//			arg = str;
//			line.erase(0, arg.length());
//		}
//	}
//	return arg;
//}

std::string ParserTr::parseArgument(std::string& line) {
	std::string arg;

	if (txtFormat(line.substr(0, line.find_first_of(" \t\n\v")))) {
		arg = line.substr(0, line.find_first_of(" \t\n\v"));
		line.erase(0, line.find_first_of(" \t\n\v"));
		trim(line);
	}

	return arg;
}

std::array<std::string, 2> ParserTr::parseWhatWith(std::string& line) {
	std::array<std::string, 2> tok;

	for (int i = 0; i < 2; i++) {
		if (!line.empty()) {
			if (line[0] == '"') {
				tok[i] = line.substr(0, line.find_first_of('"', 1) + 1);
				line.erase(0, tok[i].length());
				//eraseWhites(line);
				trim(line);
			}
		}
		else break;
	}
	return tok;
}
