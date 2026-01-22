#include "CommandWithArg.h"

#include "Interpreter.h"
#include "Reader.h"
#include "Redirection.h"

#include "Utils.h"
#include "Exceptions.h"

#include <iostream>

CommandWithArg::CommandWithArg(std::string argument) : m_reader(nullptr), arg(argument) {}

CommandWithArg::~CommandWithArg() {
	delete m_reader;
}

void CommandWithArg::findInput() {
	std::string filepath;

	if (piped && !firstInPipe) {    // Previous commands output (pipe)?
		input = Interpreter::getInstance().getPipeInput();
	}
	
	if (redir) {
		if (piped && !firstInPipe) {
			throw ComExecError("Pipe: Input redirection can only be done on the first command");
		}
		filepath = redir->getInputFile();	// Input redirection
		if (!fileExists(filepath)) {
			throw FileError("File " + filepath + " doesn't exist");
		}
	}
	if (quoted(arg)) {			    // Argument is under the quotes?
		if (piped && !firstInPipe) {
			throw ComExecError("Pipe: Argument can only be given to the first command");
		}
		input = unquote(arg);
	}
	else if (arg.empty()) {			// Empty argument?
		if (!filepath.empty()) {	// File input (redirection case)?
			m_reader = new FileReader(filepath);
			input = m_reader->getText();
		}
		else {						// Console input?
			if (!piped || firstInPipe) {
				m_reader = new ConsoleReader;
				input = m_reader->getText();
			}
		}
	}
	else if (txtFormat(arg)) {		// File input?
		if (!fileExists(arg)) {
			throw FileError("File " + arg + " doesn't exist");
		}
		if (piped && !firstInPipe) {
			throw ComExecError("Pipe: Argument can only be done on the first command");
		}
		m_reader = new FileReader(arg);
		input = m_reader->getText();
	}
	else {
		std::cout << "Wrong token" << '\n';
	}
}

//void CommandWithArg::findOutput() {
//	std::string filepath;
//
//	if (piped) {				// Input for the next command in pipe?
//		Interpreter::getInstance().setNextPipeInput(output);
//	}
//	if (redir) {				// Output redirection?
//		filepath = redir->getOutputFile();
//	}
//	if (!filepath.empty()) {	// File output in append mode (redirection)
//		if (redir && redir->appendMode()) {
//			std::ofstream file(filepath, std::ios::app);
//			file << output;
//		}
//		else {					// File output in trunc mode (redirection)
//			std::ofstream file(filepath, std::ios::out | std::ios::trunc);
//			file << output;
//		}
//	}
//	else if (!piped || lastInPipe) {	// Console output
//			std::cout << output;
//	}
//}
