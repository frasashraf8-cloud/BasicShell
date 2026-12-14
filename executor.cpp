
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

    if (args.empty()) {
        return;
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return;
    }

    if (pid == 0) {

        vector<string> commandArgs = args;
        vector<char*> argv;

        for (string& arg : commandArgs) {
            argv.push_back(arg.data());
        }

        argv.push_back(nullptr);

        execvp(argv[0], argv.data());

        perror("execvp");
        _exit(EXIT_FAILURE);

    } else {

        int status;

        while (waitpid(pid, &status, 0) == -1) {

            if (errno != EINTR) {
                perror("waitpid");
                break;
            }
        }
    }
}
