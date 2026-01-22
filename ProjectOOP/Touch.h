#ifndef TOUCH_H
#define TOUCH_H

#include "CommandWithArg.h"

class Touch : public CommandWithArg {
public:

	Touch(std::string filename);

	// Creates an empty file in the current directory
	virtual void execute() override;
};

#endif