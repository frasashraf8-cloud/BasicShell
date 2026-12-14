
#include "executor.h"

#include <iostream>
#include <vector>
#include <string>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <cstdlib>
#include <cerrno>

using namespace std;

void executeCommand(const vector<string>& args) {

    // Ignore empty commands
    if (args.empty()) {
        return;
    }

    // Create a child process
    pid_t pid = fork();

    if (pid < 0) {
        // fork() failed
        perror("fork");
        return;
    }

    if (pid == 0) {

        // Child process

        vector<string> commandArgs = args;
        vector<char*> argv;

        // Convert arguments into the format execvp expects
        for (string& arg : commandArgs) {
            argv.push_back(arg.data());
        }

        // execvp requires the last element to be nullptr
        argv.push_back(nullptr);

        // Execute the requested command
        execvp(argv[0], argv.data());

        // Reached only if execvp fails
        perror("execvp");
        _exit(EXIT_FAILURE);

    } else {

        // Parent process

        int status;

        // Wait for the child process to finish
        while (waitpid(pid, &status, 0) == -1) {

            if (errno != EINTR) {
                perror("waitpid");
                break;
            }
        }
    }
}
