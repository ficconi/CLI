#include "Head.h"

#include <sstream>

#include "Exceptions.h"

Head::Head(std::string opt, std::string arg, Redirection* redir, bool piped, bool firstInPipe, bool lastInPipe) :
	Command(redir, piped, firstInPipe, lastInPipe), CommandWithOpt(opt), CommandWithArg(arg) {}

void Head::execute() {
	findInput();
	output = getLines();
	findOutput();
}

std::string Head::getLines() const {
	if (option.substr(0, 2) != "-n") {
		throw ComExecError("Command 'head': Option " + option + " doesn't exist");
	}
	size_t numOfLines = std::stoi(option.substr(2));
	if (numOfLines > 99999) {
		throw ComExecError("Execution Error: Command 'head' can't get more than 99999 lines");
	}
	std::stringstream ss(input);

	std::string lines;
	for (int i = 0; i < numOfLines; i++) {
		std::string str;
		std::getline(ss, str);
		lines += str + '\n';
		if (ss.eof()) break;
	}

	return lines;
}