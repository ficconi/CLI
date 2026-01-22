#include "Rm.h"

#include <iostream>

Rm::Rm(std::string filename) : CommandWithArg(filename) {}

void Rm::execute() {
    if (remove(arg.c_str()) != 0) {
        // An error occurred
        std::cerr << "Error deleting file: ";
        perror(arg.c_str()); // Prints a system-specific error message
    }
}