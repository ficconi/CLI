#include "Touch.h"

#include "Utils.h"

#include <iostream>

Touch::Touch(std::string filename) : CommandWithArg(filename) {}

void Touch::execute() {
	if (!fileExists(arg)) {
		std::ofstream newFile(arg);
	}
	else {
		std::cout << "File: " << arg << " already exists";
	}
}