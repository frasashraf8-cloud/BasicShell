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

---------------------------------------------

## Member 2: Process Creation and Command Execution

Implemented external command execution using Linux process management system calls.

### Implemented Features

- **Process Creation (`fork()`):** Creates a child process to execute external commands.
- **Command Execution (`execvp()`):** Executes external Linux programs within the child process.
- **Foreground Process Management (`waitpid()`):** Makes the parent shell wait for foreground commands to finish before displaying the next prompt.
- **Error Handling:** Handles process creation failures and unsuccessful command execution.
- **Process Separation:** Maintains the shell as the parent process while external commands execute in child processes.

### Additional Improvement

- Updated the shell prompt to display the current working directory using `getcwd()`.
- Added a `help` built-in command to display available built-in and common external commands.

### Files

- `executor.cpp`
- `executor.h`
- Updated `main.cpp`

The implementation was compiled and tested successfully on Kali Linux, with external commands executing through the shell.

Added basic input validation and error handling, including handling empty commands and invalid directory paths.

Organized the implementation into three files: "main.cpp", "parser.cpp", and "parser.h".

The project was compiled and tested successfully on Kali Linux. The source files were also uploaded to the team's GitHub repository.
