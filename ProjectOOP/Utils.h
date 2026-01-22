#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <fstream>

/*
	Contains utilites (functions) that are frequently used
*/

static bool quoted(const std::string& str) {
	return !str.empty() && str.front() == '"' && str.back() == '"';
}

static void ltrim(std::string& s) {
	s.erase(s.begin(), std::find_if(s.begin(), s.end(),
		[](unsigned char ch) { return !std::isspace(ch); }));
}

static void rtrim(std::string& s) {
	s.erase(std::find_if(s.rbegin(), s.rend(),
		[](unsigned char ch) { return !std::isspace(ch); }).base(), s.end());
}

static void trim(std::string& s) {
	ltrim(s);
	rtrim(s);
}

static std::string unquote(std::string str) {
	if (quoted(str)) {
		str.erase(0, 1);
		str.erase(str.length() - 1, 1);
	}
	return str;
}

static bool txtFormat(std::string filename) {
	return filename.length() > 4 && (filename[0] != '<' && filename[0] != '>') && filename.substr(filename.length() - 4) == ".txt";
}

static bool fileExists(const std::string& filePath) {
	if (!filePath.empty()) {
		std::ifstream f(filePath.c_str());
		return f.good();
	}
}

static std::string getCommandName(const std::string& line) {
	if (!line.empty()) {
		return line.substr(0, line.find_first_of(" \t\n\v<>"));
	}
	return "";
}

static bool pipeline(const std::string& line) {
	bool insideQuotes = false;

	for (size_t i = 0; i < line.length(); ++i) {
		if (line[i] == '"')
			insideQuotes = !insideQuotes;  // toggle inside-quote state

		// only count '|' if it's outside quotes
		else if (line[i] == '|' && !insideQuotes)
			return true;
	}

	return false;
}

//static void eraseWhites(std::string& str) {
//	if (!str.empty()) {
//		str.erase(0, str.find_first_not_of(" \t\n\r"));
//		if (!str.empty() && std::isspace(str.back())) {
//			if (str.length() > 2 && str.front() == '"') {
//				size_t ind = str.find_first_of('"', 1);
//				if (ind != std::string::npos) str.erase(ind + 1);
//			}
//			else {
//				str.erase(str.find_first_of(" \t\n\v"));
//			}
//		}
//		
//	}
//}

static void eraseWhites(std::string& str) {
	if (str.empty()) return;

	size_t start = str.find_first_not_of(" \t\n\r");
	if (start != std::string::npos)
		str.erase(0, start);

	size_t end = str.find_last_not_of(" \t\n\r");
	if (end != std::string::npos && end + 1 < str.size())
		str.erase(end + 1);

	if (str.front() == '"' && str.back() != '"') {
		size_t closingQuote = str.find('"', 1);
		if (closingQuote != std::string::npos)
			str.erase(closingQuote + 1);
	}
}


#endif