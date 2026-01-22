#ifndef COMMAND_WITH_ARG_H
#define COMMAND_WITH_ARG_H

#include "Command.h"

class Reader;

// Base class for the commands that can have argument
class CommandWithArg : public virtual Command {
public:

	CommandWithArg(std::string arg);
	virtual ~CommandWithArg();

protected:

	// Searches for the source of input
	void findInput();
	// Searches for the right output stream
	/*void findOutput();*/

	// Reader object - reads the input stream for the command to process
	Reader* m_reader;
	// Commands argument
	std::string arg;
	// Commands input
	std::string input;
};

#endif