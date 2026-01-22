#include "Tr.h"

#include "Utils.h"

Tr::Tr(std::string arg, std::string _what, std::string _with, Redirection* redir, bool piped, bool firstInPipe, bool lastInPipe) :
	Command(redir, piped, firstInPipe, lastInPipe), CommandWithArg(arg), what(_what), with(_with) {}

void Tr::execute() {
	findInput();
	output = replaceSubstring();
	findOutput();
}

std::string Tr::replaceSubstring() const {
	std::string mod = input;
	size_t pos = 0;

	while ((pos = mod.find(unquote(what), pos)) != std::string::npos) {
		mod.replace(pos, unquote(what).length(), unquote(with));
		pos += unquote(with).length();
	}

	return mod;
}
