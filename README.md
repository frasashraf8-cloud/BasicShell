# BasicShell Implementation
Repository for our OS project (Basic Shell Implementation)

## Project Overview
The Basic Shell Implementation project aims to develop a simple command-line
interpreter using C++. The shell will allow users to enter commands, execute programs,
manage processes, and perform basic input/output operations.

## Main Features
#### Our shell will support:
- Command Execution: Execute external Linux programs.
- Built-in Commands: Support commands such as cd and exit.
- Background Processes: Execute commands using &.
- Input/Output Redirection: Support < and >.
- Piping: Allow commands to communicate using |.
- Signal Handling: Handle signals such as SIGINT and SIGCHLD.


## Technologies Used
- Programming Language: C++
- Operating System: Kali Linux
- Code Editor: Visual Studio Code
- Compiler: G++
- Virtualization: VMware Workstation

---------------------------------------------

## Member 1: Shell Interface and Command Parsing

Completed the initial implementation of the shell interface using C++. The shell displays a custom command prompt ("myshell>"), accepts user input using "getline()", and parses commands into individual arguments using "std::vector" and "std::istringstream".

### Implemented the two built-in commands:

#### - cd: Changes the shell's current working directory, including support for returning to the home directory.
#### - exit: Terminates the shell safely.

Added basic input validation and error handling, including handling empty commands and invalid directory paths.

Organized the implementation into three files: "main.cpp", "parser.cpp", and "parser.h".

The project was compiled and tested successfully on Kali Linux. The source files were also uploaded to the team's GitHub repository.
