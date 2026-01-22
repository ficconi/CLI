#ifndef COMMAND_FACTORY_H
#define COMMAND_FACTORY_H

#include <string>

class Command;

// Factory DP
// Used for creating the command object
class CommandFactory {
public:

	// Static; Creates the command object
	static Command* create(std::string line, bool piped = false, bool firstInPipe = false, bool lastInPipe = false);
};

#endif