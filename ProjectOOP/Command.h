#ifndef COMMAND_H
#define COMMAND_H

#include <string>

class Redirection;

// Pure virtual class, from which various types of commands are inherited
class Command {
public:

	Command();
	Command(Redirection* redir, bool piped, bool firstInPipe, bool lastInPipe);

	virtual ~Command();

	// Pure virtual, redefined in inherited classes
	// Main method for command execution
	virtual void execute() = 0;

protected:

	void findOutput(std::string comName = "");

	// Through this object, the redirection is achieveable
	Redirection* redir;

	// Commands output is stored here
	std::string output;

	// Indicates if command is inside a pipe
	bool piped;
	// Indicates if the first command in pipe is in processing
	bool firstInPipe;
	// Indicates if the last command in pipe is in processing
	bool lastInPipe;
};

#endif