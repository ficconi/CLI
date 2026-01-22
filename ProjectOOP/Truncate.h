#ifndef TRUNCATE_H
#define TRUNCATE_H

#include "CommandWithArg.h"

class Truncate : public CommandWithArg {
public:

	Truncate(std::string filename);

	// Deletes the content of a specified file from the current directory
	virtual void execute() override;
};

#endif