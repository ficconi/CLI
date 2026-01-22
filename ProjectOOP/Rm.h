#ifndef RM_H
#define RM_H

#include "CommandWithArg.h"

class Rm : public CommandWithArg {
public:

	Rm(std::string filename);

	// Deletes the specified file from the current directory 
	virtual void execute() override;
};

#endif