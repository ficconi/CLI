#include "Echo.h"

#include <iostream>

Echo::Echo(std::string arg, Redirection* r, bool piped, bool firstInPipe, bool lastInPipe) : 
	Command(r, piped, firstInPipe, lastInPipe), CommandWithArg(arg) {}

void Echo::execute() {
	findInput();
	output = input;
	findOutput();
}
