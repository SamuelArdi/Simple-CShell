# CShell

A small Unix-style shell written in C. It reads a line, splits it into words, and either runs a built-in command or launches the program you typed.

I made this as a learning project to understand how shells work: `fork`, `execvp`, `waitpid`, and a basic read-parse-execute loop.

## Features

- Runs external programs (`ls`, `echo`, `gcc`, ...) with arguments
- Built-in commands:
  - `cd [dir]` - change directory
  - `help` - list the built-in commands
  - `exit` - quit the shell
- Ctrl-C interrupts the running program without closing the shell
- Ctrl-D (end of input) exits the shell
- Works with piped input, e.g. `printf 'echo hi\nexit\n' | ./cshell`

## Requirements

- Linux, WSL, or another POSIX system (it uses `fork`, `execvp` and `waitpid`, so it does **not** build on native Windows)
- `gcc` and `make` (or any C compiler)

## Build
With gcc:

```sh
gcc -Wall -Wextra -g -o cshell CShell.c CShell_Builtins.c
```

Or with Make:

```sh
make
```

## Run

```sh
./cshell
```

Example session:

```
> ls
CShell.c  CShell_Builtins.c  CShell_Builtins.h  README.md  cshell
> cd ..
> help
Samuel Ardi's Simple CShell
Type program names and arguments, and hit enter.
The following are built in:
 cd
 help
 exit
Use the man command for information on other programs.
> exit
```

## Project structure

| File | Purpose |
| --- | --- |
| `CShell.c` | Main loop: reading input, splitting it into arguments, launching programs |
| `CShell_Builtins.c` | Implementations of the built-in commands (`cd`, `help`, `exit`) |
| `CShell_Builtins.h` | Declarations shared between the two source files |

## Limitations

This is a minimal shell. It does not support:

- Quoting (`echo "hello world"` is split into two words)
- Pipes (`|`) or redirection (`>`, `<`)
- Background jobs (`&`)
- Environment variable or `~` expansion
- Command history or line editing

## Ideas for later
A set of ideas in no particular order of importance:

- Native support for Windows
- Line editing and history with GNU `readline`
- Quoted arguments
- Redirection and pipes
- A Makefile
