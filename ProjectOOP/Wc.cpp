#include "Wc.h"

#include <iostream>
#include <sstream>

#include "Exceptions.h"
//df
Wc::Wc(std::string opt, std::string arg, Redirection* r, bool piped, bool firstInPipe, bool lastInPipe) :
	Command(r, piped, firstInPipe, lastInPipe), CommandWithOpt(opt), CommandWithArg(arg) {}

void Wc::execute() {
	findInput();
	output = std::to_string(countEl());
	findOutput();
}

size_t Wc::countEl() const {
	if (option == "-w") {
		return wordCount();
	}
	else if (option == "-c") {
		return charCount();
	}
	else {
		throw ComExecError("Command 'wc': Option " + option + " doesn't exist");
	}
}

size_t Wc::wordCount() const {
	std::stringstream ss(input);
	std::string word;
	size_t count = 0;
	while (ss >> word) count++;
	return count;
}