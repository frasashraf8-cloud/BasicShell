#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>
#include <cstdlib>

#include "parser.h"

using namespace std;

int main() {
    string input;
    vector<string> args;

    while (true) {
        cout << "myshell> ";

        if (!getline(cin, input)) {
            break;
        }

        args = parseCommand(input);

        if (args.empty()) {
            continue;
        }

        if (args[0] == "exit") {
            if (args.size() == 1) {
                cout << "Exiting shell..." << endl;
                break;
            }

            cout << "Usage: exit" << endl;
            continue;
        }

        if (args[0] == "cd") {
            if (args.size() > 2) {
                cout << "Usage: cd [directory]" << endl;
                continue;
            }

            const char* path;

            if (args.size() == 1) {
                path = getenv("HOME");
            } else {
                path = args[1].c_str();
            }

            if (path == nullptr || chdir(path) != 0) {
                perror("cd");
            }

            continue;
        }

        // External commands will be implemented with Member 2
        cout << "Command received: " << args[0] << endl;
    }

    return 0;
}