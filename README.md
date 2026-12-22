# Basic Shell Implementation

## Project Overview

Basic Shell is a simple command-line interface (CLI) developed in C++ on Linux. It allows users to execute built-in and external commands, manage foreground and background processes, redirect input and output, and connect commands using pipes.

The project demonstrates fundamental Operating Systems concepts, including process creation, process execution, process synchronization, file descriptor management, and signal handling.

## Features

### 1. Built-in Commands
- `cd [directory]`: Changes the current working directory.
- `exit`: Terminates the shell.
- `help`: Displays available commands and usage information.

### 2. External Command Execution
- Uses `fork()` to create child processes.
- Uses `execvp()` to execute external Linux programs.
- Uses `waitpid()` to manage foreground processes.
- Supports common Linux commands such as `ls`, `pwd`, `cat`, `mkdir`, `echo`, and others.

### 3. Background Processes
- Supports running commands in the background using `&`.
- Allows the shell to continue accepting commands while background processes execute.
- Displays the process ID (PID) of background processes.

Example:
```bash
sleep 5 &
```

### 4. Input and Output Redirection
- Input redirection (`<`) reads command input from a file.
- Output redirection (`>`) writes command output to a file.
- Uses `open()` and `dup2()` to manage file descriptors.

Examples:
```bash
cat < input.txt
echo Hello > output.txt
```

### 5. Piping
- Supports connecting two commands using the pipe operator (`|`).
- Redirects the standard output of the first command to the standard input of the second command.
- Uses `pipe()` and `dup2()` for inter-process communication.
- Supports one pipe between two commands.

Example:
```bash
ls | grep cpp
```

### 6. Signal Handling
- Handles `SIGINT` to allow foreground processes to be interrupted using Ctrl+C without terminating the shell.
- Handles `SIGCHLD` to detect completed child processes and support background process cleanup.

## Technologies Used
- C++
- Linux (Kali Linux)
- GCC / G++
- Linux system calls and POSIX APIs

## Project Structure

```text
BasicShell/
├── main.cpp
├── parser.cpp
├── parser.h
├── executor.cpp
├── executor.h
├── README.md
└── .gitignore
```

| File | Description |
|---|---|
| `main.cpp` | Main shell loop, prompt, built-in commands, and command handling. |
| `parser.cpp` | Parses user input into command arguments. |
| `parser.h` | Parser function declaration. |
| `executor.cpp` | Process execution, background processes, signals, redirection, and piping. |
| `executor.h` | Executor function declarations. |

## Compilation and Execution

### Requirements
- Linux operating system
- G++ compiler
- C++17 support

### Compile
```bash
g++ -Wall -Wextra -std=c++17 main.cpp parser.cpp executor.cpp -o myshell
```

### Run
```bash
./myshell
```

## Example Commands

```bash
help
pwd
ls
cd ..
echo Hello
sleep 5 &
cat < input.txt
echo Hello > output.txt
ls | grep cpp
exit
```

## Project Scope and Limitations

- Piping currently supports one pipe connecting two commands.
- Input and output redirection are supported using `<` and `>`.
- The shell supports basic whitespace-based command parsing.
- Advanced shell features such as multiple pipes, command chaining, and full job control are outside the current project scope.

## Project Status

The required Basic Shell features have been implemented and tested, including built-in commands, external command execution, background processes, signal handling, input/output redirection, and piping.
