#ifndef PARSER_TR_H
#define PARSER_TR_H

#include "Parser.h"

// Parser class for 'tr' command
class ParserTr : public Parser {
public:

	// Parses tokens for the 'tr' command
	virtual void parseTokens(std::string& line, bool piped) override;

private:

	virtual std::string parseArgument(std::string& line) override;
	// Parses 'what' and 'with' tokens
	std::array<std::string, 2> parseWhatWith(std::string& line);
};

#endif