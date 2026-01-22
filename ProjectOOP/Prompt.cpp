#include "Prompt.h"

#include "Interpreter.h"

//#include "Utils.h"

Prompt::Prompt(std::string arg) : CommandWithArg(arg) {}

void Prompt::execute() {
	findInput();
	Interpreter::getInstance().setPrompt(input);
}
