#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <array>
#include <string>

// Parser class for all the commands with a "formal" definiton (unlike the 'tr' command)
class Parser {
public:

	Parser();
	Parser(int numOfTokens);

	virtual ~Parser();

	// Parses the commands tokens (including redirection tokens)
	virtual void parseTokens(std::string& line, bool piped);

	// Returns a token from specified by the index
	std::string getToken(int index) const;

	// Returns redirection tokens;
	// [0] - input redirection
	// [1] - output redirection
	std::array<std::string, 2> getRedirTokens() const;

protected:

	// e.g: echo> out.txt transforms into echo >out.txt
	void normalizeRedirectionSpaces(std::string& line);
	// Parses the argument token
	virtual std::string parseArgument(std::string& line);
	// Parses the redirection tokens
	void parseRedirection(std::string& line);

	// Command defined tokens
	std::vector<std::string> tokens;
	// Redirection tokens
	std::array<std::string, 2> redirTokens;

private:

	// Number of tokens
	int numOfTokens;
};

inline std::string Parser::getToken(int i) const {
	return tokens[i];
}

inline std::array<std::string, 2> Parser::getRedirTokens() const {
	return redirTokens;
}

#endif