#ifndef TR_H
#define TR_H

#include "CommandWithArg.h"

class Tr : public CommandWithArg {
public:

	Tr(std::string arg, std::string what, std::string with, Redirection* redir, bool piped, bool firstInPipe, bool lastInPipe);

	// Replaces every occurence of a specified substring - 'what', with other specified substring 'with' inside the input
	virtual void execute() override;

private:

	// Replaces every occurence of a specified substring - 'what', with other specified substring 'with' inside the input 
	std::string replaceSubstring() const;

	// Substring to be replaced
	std::string what;
	// Substring to replace 'what'
	std::string with;
};

#endif