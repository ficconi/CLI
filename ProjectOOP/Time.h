#ifndef TIME_H
#define TIME_H

#include "Command.h"

class Time : public Command {
public:

	Time(Redirection* redir, bool piped, bool firstInPipe, bool lastInPipe);

	// Outputs the system time
	virtual void execute() override;
};

#endif