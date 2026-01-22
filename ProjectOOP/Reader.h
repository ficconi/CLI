#ifndef READER_H
#define READER_H

#include <string>
#include <fstream>

// Pure virtual class
// Serves as a base class for specific readers
class Reader {
public:

	virtual ~Reader();

	std::string getText() const;

	// Gets a next line from the input source (depends on the source)
	virtual std::string getNextLine() const = 0;
	// Checks if it's the end of read
	virtual bool endOfRead() const = 0;
};

// File Reader class
class FileReader : public Reader {
public:

	FileReader(std::string filename);
	~FileReader();

	// Gets a next line from file
	virtual std::string getNextLine() const override;
	// Checks if it's the end of file (EOF)
	virtual bool endOfRead() const override;

private:

	std::ifstream* m_input;
};

// Console Reader class
class ConsoleReader : public Reader {
public:

	// Gets a next line from console
	virtual std::string getNextLine() const override;
	
	// Checks if it's the end of console input
	virtual bool endOfRead() const override;
};

#endif