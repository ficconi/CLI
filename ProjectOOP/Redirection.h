#ifndef REDIRECTION_H
#define REDIRECTION_H

#include <string>
#include <array>

class Redirection {
public:

	Redirection(const std::array<std::string, 2> redirTokens);
	// Initializes filepaths to the input and output text files
	void initStreams(const std::array<std::string, 2> redirTokens);

	const std::string getInputFile() const;
	const std::string getOutputFile() const;
	const bool appendMode() const;

private:

	// filepath to the input file
	std::string inputFile;
	// filepath to the output file
	std::string outputFile;

	bool append;
};

inline const std::string Redirection::getInputFile() const {
	return inputFile;
}

inline const std::string Redirection::getOutputFile() const {
	return outputFile;
}

inline const bool Redirection::appendMode() const {
	return append;
}

#endif