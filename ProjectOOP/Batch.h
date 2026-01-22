#ifndef BATCH_H
#define BATCH_H

#include "CommandWithArg.h"

class Batch : public CommandWithArg {
public:

	Batch(std::string arg, Redirection* redir, bool piped, bool firstInPipe, bool lastInPipe);

	// Runs the commands inside the batch (same as inputing the commands from the console,
	// but instead of that, it takes a batch of commands and executes them line by line).
	// If error occures, throws an exception for a line at which the error occured (the message can be seen at a specified output destination),
	// and then continues to the next line.
	virtual void execute() override;

private:

	// Runs the commands inside the batch (same as inputing the commands from the console,
	// but instead of that, it takes a batch of commands and executes them line by line).
	// If error occures, throws an exception for a line at which the error occured (the message can be seen at a specified output destination),
	// and then continues to the next line.
	void runBatch();
};

#endif