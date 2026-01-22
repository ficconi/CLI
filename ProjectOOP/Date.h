#ifndef DATE_H
#define DATE_H

#include "Command.h"

class Date : public Command {
public:

	Date(Redirection* redir, bool piped, bool firstInPipe, bool lastInPipe);

	// Outputs the date
	virtual void execute() override;
};

#endif