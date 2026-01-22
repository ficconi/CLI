#include "Batch.h"

#include "Command.h"
#include "CommandFactory.h"

#include <sstream>
#include <iostream>

#include "Interpreter.h"

#include "Utils.h"

#include "Exceptions.h"

Batch::Batch(std::string arg, Redirection* redir, bool piped, bool firstInPipe, bool lastInPipe) :
    Command(redir, piped, firstInPipe, lastInPipe), CommandWithArg(arg) {}

void Batch::execute() {
	findInput();
    runBatch();
}

void Batch::runBatch() {
    std::stringstream ss(input);

    while (!ss.eof()) {
        try {
            std::string line;
            std::getline(ss, line);

            //Command* command = CommandFactory::create(line);
            //if (command) {
            //    command->execute();
            //    std::cout << std::endl;
            //}

            if (pipeline(line)) {
                Interpreter::getInstance().runPipe(line);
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
            output = std::string(e.what()) + '\n';
            findOutput("batch");
            std::cout << '\n';
        }
        catch (FileError& e) {
            output = std::string(e.what()) + '\n';
            findOutput("batch");
            std::cout << '\n';
        }
        catch (SyntaxError& e) {
            output = std::string(e.what()) + '\n';
            findOutput("batch");
            std::cout << '\n';
        }
    }
}
