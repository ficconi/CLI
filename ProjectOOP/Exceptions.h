#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>

#include <string>

class SyntaxError : public std::exception {
public:

	SyntaxError(std::string msg) : exception(msg.c_str()) {}
};

class FileError : public std::exception {
public:

	FileError(std::string msg) : exception(msg.c_str()) {}
};

class ComExecError : public std::exception {
public:

	ComExecError(std::string msg) : exception(msg.c_str()) {}
};

#endif