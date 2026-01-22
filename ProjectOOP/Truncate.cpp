#include "Truncate.h"

#include <iostream>
#include <fstream>

#include "Utils.h"

Truncate::Truncate(std::string filename) : CommandWithArg(filename) {}

void Truncate::execute() {
	if (fileExists(arg)) {
		std::ofstream file(arg, std::ios::out | std::ios::trunc);
	}
	else {
		std::cout << "File: " << arg << " doesn't exist";
	}
}

