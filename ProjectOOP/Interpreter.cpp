#include "Interpreter.h"

#include "Command.h"
#include "CommandFactory.h"
#include "Utils.h"

#include <iostream>
#include <sstream>
#include <vector>

#include "Exceptions.h"

Interpreter::Interpreter() : prompt("$ ") {}

Interpreter& Interpreter::getInstance() {
	static Interpreter instance;
	return instance;
}

void Interpreter::run() const {
    std::string line;

    while (1) {
        try {
            std::cout << prompt;
            std::getline(std::cin, line);
            if (line == "exit") break;
            lexicalCommandLineChecker(line);

            if (pipeline(line)) {
                runPipe(line);
            }
            else {
                Command* command = CommandFactory::create(line);
                if (command) {
                    command->execute();
                    std::cout << '\n';
                }

                delete command;
            }
        }
        catch (ComExecError& e) {
            std::cerr << e.what() << '\n';
        }
        catch (FileError& e) {
            std::cerr << e.what() << '\n';
        }
        catch (SyntaxError& e) {
            std::cerr << e.what() << '\n';
        }
    }
}

void Interpreter::runPipe(const std::string& line) const {
    std::vector<std::string> segments;
    bool insideQuotes = false;

    std::string currPart;
    size_t pos;
    for (pos = 0; pos < line.size(); pos++) {
        char c = line[pos];

        if (c == '"') {
            insideQuotes = !insideQuotes;  // Toggle inside/outside quotes
        }
        else if (c == '|' && !insideQuotes) {
            // Split only if we're outside quotes
            segments.push_back(currPart);
            currPart.clear();
            continue;
        }

        currPart += c;
    }

    segments.push_back(currPart);

    bool firstInPipe = true;
    bool lastInPipe = false;
    for (int i = 0; i < segments.size(); i++) {
        if (i == segments.size() - 1) lastInPipe = true;
        Command* com = CommandFactory::create(segments[i], true, firstInPipe, lastInPipe);
        if (com) {
            com->execute();
        }
        delete com;
        if (i == 0) firstInPipe = false;
    }
    lastInPipe = false;
    
    std::cout << '\n';
}

void Interpreter::lexicalCommandLineChecker(const std::string& line) {
    std::string allowed = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789\"'|<>-. \\";
    std::vector<int> unsupportedCharacters;
    bool insideQuotes = false;

    for (int i = 0; i < (int)line.size(); ++i) {
        char c = line[i];

        if (c == '"') {
            insideQuotes = !insideQuotes;
            continue;
        }

        if (insideQuotes)
            continue;

        if (allowed.find(c) == std::string::npos) {
            unsupportedCharacters.push_back(i);
        }
    }

    if (!unsupportedCharacters.empty()) {
        std::string msg;
        msg = "Error: unexpected characters\n";
        msg += line + '\n';

        std::string marker(line.size(), ' ');
        for (int i : unsupportedCharacters)
            marker[i] = '^';
        msg += marker;

        throw ComExecError(msg);
    }
}