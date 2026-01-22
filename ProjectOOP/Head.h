#ifndef HEAD_H
#define HEAD_H

#include "CommandWithArg.h"
#include "CommandWithOpt.h"

class Head : public CommandWithArg, public CommandWithOpt {
public:

	Head(std::string opt, std::string arg, Redirection* redir, bool piped, bool firstInPipe, bool lastInPipe);

	// Outputs the specified number of lines from the input stream
	virtual void execute() override;

private:

	// Gets specified number of lines from the input stream
	std::string getLines() const;
};

#endif