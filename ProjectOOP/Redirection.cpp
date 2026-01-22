#include "Redirection.h"

Redirection::Redirection(const std::array<std::string, 2> redirTokens) : append(false) {
	initStreams(redirTokens);
}

void Redirection::initStreams(const std::array<std::string, 2> redirTokens) {
	std::string token_1 = redirTokens[0];
	std::string token_2 = redirTokens[1];
	if (!token_1.empty()) {
		if (token_1[0] == '<') {
			inputFile = token_1.substr(1);
		}
		else if (token_1[0] == '>') {
			if (token_1.length() > 1 && token_1[1] == '>') {
				outputFile = token_1.substr(2);
				append = true;
			}
			else {
				outputFile = token_1.substr(1);
			}
		}
	}
	if (!token_2.empty()) {
		if (token_2[0] == '<') {
			inputFile = token_2.substr(1);
		}
		else if (token_2[0] == '>') {
			if (token_2.length() > 1 && token_2[1] == '>') {
				outputFile = token_2.substr(2);
				append = true;
			}
			else {
				outputFile = token_2.substr(1);
			}
		}
	}
}


