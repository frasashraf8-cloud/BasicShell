#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>
#include <cstdlib>
#include <csignal>

#include "parser.h"
#include "executor.h"

using namespace std;

void displayPrompt() {
    char cwd[1024];

    if (getcwd(cwd, sizeof(cwd)) != nullptr) {
        cout << "myshell:" << cwd << "> ";
    } else {
        cout << "myshell> ";
    }
}

volatile sig_atomic_t childFinished = 0;

void handleSIGCHLD(int) {
    childFinished = 1;
}

int main() {
    string input;
    vector<string> args;

    signal(SIGINT, SIG_IGN);
    signal(SIGCHLD, handleSIGCHLD);

    while (true) {

        if (childFinished) {
            childFinished = 0;
            reapFinishedChildren();
        }

        displayPrompt();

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

        if (args[0] == "help" or args[0] == "h") {
            cout << "\n========== Basic Shell Help ==========\n";

            cout << "\nBuilt-in commands:\n";
            cout << "  cd [directory]  - Change current directory\n";
            cout << "  exit            - Exit the shell\n";
            cout << "  help or h       - Display available commands\n";

            cout << "\nProcess execution:\n";
            cout << "  &               - Run command in background\n";
            cout << "  Ctrl+C          - Interrupt foreground process\n";
            
            cout << "\nExternal commands:\n";
            cout << "  ls              - List directory contents\n";
            cout << "  pwd             - Display current directory\n";
            cout << "  mkdir           - Create a directory\n";
            cout << "  rmdir           - Remove an empty directory\n";
            cout << "  touch           - Create an empty file\n";
            cout << "  cat             - Display file contents\n";
            cout << "  cp              - Copy files\n";
            cout << "  mv              - Move or rename files\n";
            cout << "  rm              - Remove files\n";
            cout << "  echo            - Display text\n";
            cout << "  nano            - Text Editor\n";
            cout << "  tree            - Display directory tree\n";
            cout << "  whoami          - Display current user\n";
            cout << "  clear           - Clear terminal screen\n";

            cout << "\n======================================\n\n";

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

        bool background = false;

        if (!args.empty() && args.back() == "&") {
            background = true;
            args.pop_back();
        }

        if (args.empty()) {
            continue;
        }

        executeCommand(args, background);
    }

    return 0;
}