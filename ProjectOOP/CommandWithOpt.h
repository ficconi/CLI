#ifndef COMMAND_WITH_OPT_H
#define COMMAND_WITH_OPT_H

#include "Command.h"

// Base class for the commands that can have the option
class CommandWithOpt : public virtual Command {
public:

	CommandWithOpt(std::string option);

protected:

	// Commands option
	std::string option;
};

#endif