
#include "executor.h"

#include <iostream>
#include <vector>
#include <string>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <cstdlib>
#include <cerrno>
#include <csignal>

using namespace std;

void reapFinishedChildren() {
    int status;

    while (waitpid(-1, &status, WNOHANG) > 0) {
        
    }
}

void executeCommand(const vector<string>& args, bool background) {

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

        signal(SIGINT, SIG_DFL);

        execvp(argv[0], argv.data());

        perror("execvp");
        _exit(EXIT_FAILURE);

    } else {

        if(background){
            cout << "Process running in background with PID: " << pid << endl;
            return;
        }
        else{

            int status;

            while (waitpid(pid, &status, 0) == -1) {

                if (errno != EINTR) {
                    perror("waitpid");
                    break;
                }
            }
        }
    }
}