#ifndef ECHO_H
#define ECHO_H

#include "CommandWithArg.h"

class Echo : public CommandWithArg {
public:

	Echo(std::string arg, Redirection* redir, bool piped, bool firstInPipe, bool lastInPipe);

	// Echoes the input to the specified output destination
	virtual void execute() override;
};

#endif