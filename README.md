# BasicShell Implementation

A simple command-line shell developed in C++ for our Operating Systems project.

## Project Overview

The BasicShell Implementation project aims to develop a basic command-line interpreter that allows users to enter commands, execute programs, manage processes, and perform input/output operations.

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

---

## Member 1: Shell Interface and Command Parsing

Implemented the initial shell interface using C++.

### Implemented Features

- **Shell Loop:** Displays a custom command prompt and continuously accepts user input using `getline()`.
- **Command Parsing:** Uses `std::vector` and `std::istringstream` to separate commands into individual arguments.
- **Built-in `cd`:** Changes the shell's current working directory, including support for returning to the home directory.
- **Built-in `exit`:** Terminates the shell safely.
- **Built-in `help`:** Displays available commands and their descriptions.
- **Input Validation:** Handles empty commands and invalid directory paths.
- **Custom Prompt:** Displays the current working directory using `getcwd()`.

### Files

- `main.cpp`
- `parser.cpp`
- `parser.h`

---

## Member 2: Process Creation and Command Execution

Implemented external command execution and process management using Linux system calls.

### Implemented Features

- **Process Creation (`fork()`):** Creates child processes to execute external commands.
- **Command Execution (`execvp()`):** Executes external Linux programs within child processes.
- **Foreground Process Management (`waitpid()`):** Makes the parent shell wait for foreground commands to finish.
- **Background Execution (`&`):** Allows commands to execute without blocking the shell.
- **SIGINT Handling:** Prevents Ctrl+C from terminating the shell while allowing foreground commands to be interrupted.
- **SIGCHLD Handling:** Detects child process termination and supports cleaning up completed background processes.
- **Error Handling:** Handles process creation failures, unsuccessful command execution, and waiting errors.

### Files

- `executor.cpp`
- `executor.h`
- Updated `main.cpp`

---

## Compilation and Execution

Compile the project using:

```bash
g++ -Wall -Wextra -std=c++17 main.cpp parser.cpp executor.cpp -o myshell
```

Run the shell:

```bash
./myshell
```

## Example Commands

```bash
help
pwd
ls -l
cd ..
echo Hello
sleep 10 &
exit
```

---

## Project Status

The shell interface, command parsing, and basic process execution have been implemented. Input/output redirection and piping remain part of the project's remaining implementation work.
