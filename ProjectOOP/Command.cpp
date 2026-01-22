#include "Command.h"

#include "Interpreter.h"
#include "Redirection.h"

#include <fstream>
#include <iostream>

#include "Utils.h"

#include "Exceptions.h"

Command::Command() : redir(nullptr), piped(false), firstInPipe(false), lastInPipe(false) {}

Command::Command(Redirection* r, bool _piped, bool _firstInPipe, bool _lastInPipe) :
	redir(r), piped(_piped), firstInPipe(_firstInPipe), lastInPipe(_lastInPipe) {}

Command::~Command() {
	delete redir;
}

void Command::findOutput(std::string comName) {
	std::string filepath;

	if (piped) {				// Input for the next command in pipe?
		Interpreter::getInstance().setNextPipeInput(output);
	}
	if (redir) {				// Output redirection?
		if (piped && !lastInPipe) {
			throw ComExecError("Pipe: Output redirection can only be done on the last command");
		}
		filepath = redir->getOutputFile();
	}
	if (!filepath.empty()) {	// File output in append mode (redirection)
		if ((redir && redir->appendMode()) || comName == "batch") {
			std::ofstream file(filepath, std::ios::app);
			file << output;
		}
		else {					// File output in trunc mode (redirection)
			std::ofstream file(filepath, std::ios::out | std::ios::trunc);
			file << output;
		}
	}
	else if (!piped || lastInPipe) {	// Console output
		std::cout << output;
	}
}
