#include "parser.h"
#include <sstream>

std::vector<std::string> parseCommand(const std::string& input) {
    std::vector<std::string> args;
    std::istringstream stream(input);

    std::string token;

    while (stream >> token) {
        args.push_back(token);
    }

    return args;
}