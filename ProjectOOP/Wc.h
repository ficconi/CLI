#ifndef WC_H
#define WC_H

#include "CommandWithArg.h"
#include "CommandWithOpt.h"

class Redirection; 

class Wc : public CommandWithArg, public CommandWithOpt {
public:

	Wc(std::string opt, std::string arg, Redirection* redir, bool piped, bool firstInPipe, bool lastInPipe);

	// Counts the specified elements in the input
	// -w: Counts words
	// -c: Counts characters
	virtual void execute() override;

private:

	// Counts elements (elements counted depend on the option)
	size_t countEl() const;
	// Counts words
	size_t wordCount() const;
	// Counts characters
	size_t charCount() const;
};

inline size_t Wc::charCount() const {
	return input.length();
}

#endif