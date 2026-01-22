#include "CommandFactory.h"

#include "Commands.h"
#include "Parsers.h"
#include "Redirection.h"

#include "Utils.h"
#include "Exceptions.h"
#include <unordered_map>
#include <iostream>

Command* CommandFactory::create(std::string line, bool piped, bool firstInPipe, bool lastInPipe) {
    if (line.empty()) return nullptr;

    enum CommandNames { time, date, prompt, touch, truncate, rm, echo, batch, wc, head, tr };

    std::unordered_map<std::string, enum CommandNames> commandMap{
        { "time", time },
        { "date", date },
        { "prompt", prompt },
        { "touch", touch },
        { "truncate", truncate },
        { "rm", rm },
        { "echo", echo },
        { "batch", batch },
        { "wc", wc },
        { "head", head },
        { "tr", tr }
    };

    Command* comm = nullptr;
    Parser* p = nullptr;
    Redirection* redir = nullptr;

    line.erase(0, line.find_first_not_of(" \t\n\v"));
    std::string comName = getCommandName(line);

    auto it = commandMap.find(comName);
    if (it == commandMap.end()) {
        throw ComExecError("Command " + comName + " doesn't exist");
    }

    switch (it->second) {
    case echo: {
        p = new Parser(2);
        p->parseTokens(line, piped);
        std::array<std::string, 2> redirTokens = p->getRedirTokens();
        if (!redirTokens[0].empty() || !redirTokens[1].empty())
            redir = new Redirection(redirTokens);
        comm = new Echo(p->getToken(1), redir, piped, firstInPipe, lastInPipe);
        break;
    }
    case prompt: {
        p = new Parser(2);
        p->parseTokens(line, piped);
        comm = new Prompt(p->getToken(1));
        break;
    }
    case time: {
        p = new Parser(1);
        p->parseTokens(line, piped);
        std::array<std::string, 2> redirTokens = p->getRedirTokens();
        if (!redirTokens[0].empty() || !redirTokens[1].empty())
            redir = new Redirection(redirTokens);
        comm = new Time(redir, piped, firstInPipe, lastInPipe);
        break;
    }
    case date: {
        p = new Parser(1);
        p->parseTokens(line, piped);
        std::array<std::string, 2> redirTokens = p->getRedirTokens();
        if (!redirTokens[0].empty() || !redirTokens[1].empty())
            redir = new Redirection(redirTokens);
        comm = new Date(redir, piped, firstInPipe, lastInPipe);
        break;
    }
    case touch: {
        p = new Parser(2);
        p->parseTokens(line, piped);
        comm = new Touch(p->getToken(1));
        break;
    }
    case truncate: {
        p = new Parser(2);
        p->parseTokens(line, piped);
        comm = new Truncate(p->getToken(1));
        break;
    }
    case rm: {
        p = new Parser(2);
        p->parseTokens(line, piped);
        comm = new Rm(p->getToken(1));
        break;
    }
    case wc: {
        p = new Parser(3);
        p->parseTokens(line, piped);
        std::array<std::string, 2> redirTokens = p->getRedirTokens();
        if (!redirTokens[0].empty() || !redirTokens[1].empty())
            redir = new Redirection(redirTokens);
        comm = new Wc(p->getToken(1), p->getToken(2), redir, piped, firstInPipe, lastInPipe);
        break;
    }
    case head: {
        p = new Parser(3);
        p->parseTokens(line, piped);
        std::array<std::string, 2> redirTokens = p->getRedirTokens();
        if (!redirTokens[0].empty() || !redirTokens[1].empty())
            redir = new Redirection(redirTokens);
        comm = new Head(p->getToken(1), p->getToken(2), redir, piped, firstInPipe, lastInPipe);
        break;
    }
    case tr: {
        p = new ParserTr;
        p->parseTokens(line, piped);
        std::array<std::string, 2> redirTokens = p->getRedirTokens();
        if (!redirTokens[0].empty() || !redirTokens[1].empty())
            redir = new Redirection(redirTokens);
        comm = new Tr(p->getToken(1), p->getToken(2), p->getToken(3), redir, piped, firstInPipe, lastInPipe);
        break;
    }
    case batch: {
        p = new Parser(2);
        p->parseTokens(line, piped);
        std::array<std::string, 2> redirTokens = p->getRedirTokens();
        if (!redirTokens[0].empty() || !redirTokens[1].empty())
            redir = new Redirection(redirTokens);
        comm = new Batch(p->getToken(1), redir, piped, firstInPipe, lastInPipe);
        break;
    }
    }

    delete p;
    return comm;
}