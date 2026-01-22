#ifndef PROMPT_H
#define PROMPT_H

#include "CommandWithArg.h"

class Prompt : public CommandWithArg {
public:

	Prompt(std::string arg);

	// Changes the command prompt sign with the new one
	virtual void execute() override;
};

#endif