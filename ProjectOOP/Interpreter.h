#ifndef INTERPRETER_H
#define INTERPRETER_H

#include <string>

// The brain class
class Interpreter {
public:

	// Runs the inputed command line
	void run() const;
	// Runs the pipeline
	void runPipe(const std::string& line) const;

	// Singleton DP
	// Returns the reference of interpreter instance
	static Interpreter& getInstance();

	// Sets the new command prompt sign
	void setPrompt(std::string _prompt);

	// Sets the input for the next command in pipe
	void setNextPipeInput(std::string input);
	// Gets the input for the current command in pipe
	std::string getPipeInput() const;

	static void lexicalCommandLineChecker(const std::string& line);

private:

	// Singleton DP
	Interpreter();

	// Command prompt sign
	std::string prompt;

	// Updated after every command in pipe
	// Contains the input for the current command inside a pipeline
	std::string pipeInput;
};

inline void Interpreter::setPrompt(std::string _prompt) {
	prompt = _prompt;
}

inline void Interpreter::setNextPipeInput(std::string input) {
	pipeInput = input;
}

inline std::string Interpreter::getPipeInput() const {
	return pipeInput;
}

#endif