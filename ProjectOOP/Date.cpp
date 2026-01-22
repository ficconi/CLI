#define _CRT_SECURE_NO_WARNINGS

#include "Date.h"

#include <ctime>

Date::Date(Redirection* redir, bool piped, bool firstInPipe, bool lastInPipe) : Command(redir, piped, firstInPipe, lastInPipe) {}

void Date::execute() {
    time_t t = time(nullptr);
    tm* now = localtime(&t);
    char buff[11];
    strftime(buff, sizeof(buff), "%d.%m.%Y", now);
    output = buff;
    findOutput();
}
