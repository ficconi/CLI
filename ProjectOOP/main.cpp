#include "Interpreter.h"

#include <iostream>

int main() {
	std::cout << "Press ctrl + Z to stop input from console or type 'exit' to close the program\n\n";
	Interpreter::getInstance().run();
}