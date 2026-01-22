#include "Reader.h"

#include <iostream>

// Reader

Reader::~Reader() {}

// FileReader

FileReader::FileReader(std::string filename) : m_input(new std::ifstream(filename)) {}

FileReader::~FileReader() {
    m_input->close();
    delete m_input;
}

std::string FileReader::getNextLine() const {
    std::string line;
    std::getline(*m_input, line);
    line += '\n';

    return line;
}

std::string Reader::getText() const {
    std::string text;

    while (!endOfRead()) {
        text += getNextLine();
    }

    std::cin.clear();
    text.pop_back();

    return text;
}

bool FileReader::endOfRead() const {
    return m_input->eof();
}

// ConsoleReader

std::string ConsoleReader::getNextLine() const {
    std::string line;
    std::getline(std::cin, line);
    line += '\n';

    return line;
}

bool ConsoleReader::endOfRead() const {
    return std::cin.eof();
}