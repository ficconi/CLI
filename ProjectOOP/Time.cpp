#define _CRT_SECURE_NO_WARNINGS
#include "Time.h"

#include <ctime>

Time::Time(Redirection* redir, bool piped, bool firstInPipe, bool lastInPipe) : Command(redir, piped, firstInPipe, lastInPipe) {}

void Time::execute() {
    time_t t = time(nullptr);           // Returns number of seconds passed since January 1st, 1970
    tm* now = localtime(&t);
    char buff[9];
    strftime(buff, sizeof(buff), "%H:%M:%S", now);
    output = buff;
    findOutput();
}
