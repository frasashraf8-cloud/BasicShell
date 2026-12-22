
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
#include <fcntl.h>
#include <cstdio>
#include <algorithm>

using namespace std;

void reapFinishedChildren() {
    int status;

    while (waitpid(-1, &status, WNOHANG) > 0) {
        
    }
}

void executePipeCommand(const vector<string>& left,
                        const vector<string>& right,
                        bool background) {

    int pipefd[2];

    if (pipe(pipefd) == -1) {
        perror("pipe");
        return;
    }

    pid_t pid1 = fork();

    if (pid1 == 0) {
        dup2(pipefd[1], STDOUT_FILENO);

        close(pipefd[0]);
        close(pipefd[1]);

        if (background)
            signal(SIGINT, SIG_IGN);
        else
            signal(SIGINT, SIG_DFL);

        vector<char*> argv;

        for (const string& arg : left)
            argv.push_back(const_cast<char*>(arg.c_str()));

        argv.push_back(nullptr);

        execvp(argv[0], argv.data());
        perror("execvp");
        _exit(EXIT_FAILURE);
    }

    if (pid1 < 0) {
        perror("fork");
        close(pipefd[0]);
        close(pipefd[1]);
        return;
    }

    pid_t pid2 = fork();

    if (pid2 == 0) {
        dup2(pipefd[0], STDIN_FILENO);

        close(pipefd[0]);
        close(pipefd[1]);

        if (background)
            signal(SIGINT, SIG_IGN);
        else
            signal(SIGINT, SIG_DFL);

        vector<char*> argv;

        for (const string& arg : right)
            argv.push_back(const_cast<char*>(arg.c_str()));

        argv.push_back(nullptr);

        execvp(argv[0], argv.data());
        perror("execvp");
        _exit(EXIT_FAILURE);
    }

    close(pipefd[0]);
    close(pipefd[1]);

    if (pid2 < 0) {
        perror("fork");
        waitpid(pid1, nullptr, 0);
        return;
    }

    if (background) {
        cout << "Processes running in background: "
             << pid1 << ", " << pid2 << endl;
    }
    else {
        waitpid(pid1, nullptr, 0);
        waitpid(pid2, nullptr, 0);
    }
}

void executeCommand(const vector<string>& args, bool background) {

    if (args.empty()) {
        return;
    }

    for (size_t i = 0; i < args.size(); i++) {

        if (args[i] == "|") {

            if (i == 0 || i == args.size() - 1) {
                cerr << "Error: Invalid pipe command" << endl;
                return;
            }

            vector<string> left(args.begin(), args.begin() + i);
            vector<string> right(args.begin() + i + 1, args.end());

            if (find(right.begin(), right.end(), "|") != right.end()) {
                cerr << "Error: Only one pipe is supported currently" << endl;
                return;
            }

            executePipeCommand(left, right, background);
            return;
        }
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return;
    }

    if (pid == 0) {


        vector<string> commandArgs = args;
        vector<char*> argv;

        for (size_t i = 0; i < commandArgs.size(); i++) {

            if (commandArgs[i] == "<") {

                if (i + 1 >= commandArgs.size()) {
                    cerr << "Error: Missing input filename" << endl;
                    _exit(EXIT_FAILURE);
                }

                int fd = open(commandArgs[i + 1].c_str(), O_RDONLY);

                if (fd < 0) {
                    perror("open");
                    _exit(EXIT_FAILURE);
                }

                if (dup2(fd, STDIN_FILENO) < 0) {
                    perror("dup2");
                    close(fd);
                    _exit(EXIT_FAILURE);
                }

                close(fd);

                commandArgs.erase(commandArgs.begin() + i,
                                commandArgs.begin() + i + 2);

                break;
            }
        }

        for (size_t i = 0; i < commandArgs.size(); i++) {

            if (commandArgs[i] == ">") {

                if (i + 1 >= commandArgs.size()) {
                    cerr << "Error: Missing output filename" << endl;
                    _exit(EXIT_FAILURE);
                }

                int fd = open(commandArgs[i + 1].c_str(),
                            O_WRONLY | O_CREAT | O_TRUNC,
                            0644);

                if (fd < 0) {
                    perror("open");
                    _exit(EXIT_FAILURE);
                }

                if (dup2(fd, STDOUT_FILENO) < 0) {
                    perror("dup2");
                    close(fd);
                    _exit(EXIT_FAILURE);
                }

                close(fd);

                commandArgs.erase(commandArgs.begin() + i,
                                commandArgs.begin() + i + 2);

                break;
            }
        }

        for (string& arg : commandArgs) {
            argv.push_back(arg.data());
        }

        argv.push_back(nullptr);


        if (background) {
            signal(SIGINT, SIG_IGN);
        } else {
            signal(SIGINT, SIG_DFL);
        }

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