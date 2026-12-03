# MiniCatShell

MiniCatShell is a small Unix-like shell written in C as a 42 Minishell project.
It presents an interactive prompt, reads commands, parses shell syntax, expands
environment variables, and executes commands with built-ins, pipes, redirections,
and here-documents.

PS : it was a team project 

## Features

- Interactive prompt with command history through GNU Readline
- Executables resolved from `PATH` or with an explicit path
- Pipes between commands
- Input and output redirections
- Here-documents with `<<`
- Single and double quotes
- Environment variable expansion with `$VAR`
- Exit status expansion with `$?`
- Signal handling for `Ctrl-C` and `Ctrl-\`
- The following built-in commands:
  - `echo`
  - `cd`
  - `pwd`
  - `export`
  - `unset`
  - `env`
  - `exit`

## Requirements

MiniCatShell is intended for Linux and other Unix-like systems. You need:

- `cc` (a C compiler)
- GNU Make
- the GNU Readline development library
- the ncurses development library

On Debian/Ubuntu, install the dependencies with:

```bash
sudo apt update
sudo apt install build-essential libreadline-dev libncurses-dev
```

## Build

From the repository root, run:

```bash
make
```

This compiles the sources and creates the `minishell` executable.

Useful Make targets:

```bash
make          # build minishell
make clean    # remove object files
make fclean   # remove object files and the executable
make re       # rebuild everything from scratch
```

## Launch

Start the shell with:

```bash
./minishell
```

The prompt looks like:

```text
minishell $>
```

Enter commands normally. Use `exit` or `Ctrl-D` to leave the shell.

## Usage examples

### Built-ins and environment

```bash
pwd
cd ..
echo "Hello, $USER"
export NAME=MiniCat
echo $NAME
unset NAME
env
```

### External commands

```bash
ls
ls -la
/bin/echo hello
grep minishell README.md
```

### Pipes

```bash
ls | grep .c
cat README.md | wc -l
cat file.txt | sort | uniq
```

### Redirections

```bash
echo hello > output.txt
echo again >> output.txt
cat < output.txt
```

### Here-document

```bash
cat << EOF
Hello
MiniCatShell
EOF
```

The shell stores heredoc input until the matching delimiter (`EOF`) is entered.

## How it works

The main loop in `main.c`:

1. Displays the prompt with Readline.
2. Adds non-empty commands to the shell history.
3. Checks syntax and tokenizes the input.
4. Splits the command line into chunks separated by pipes.
5. Expands variables and removes quote information.
6. Resolves built-ins and external executables.
7. Applies redirections and here-documents.
8. Executes commands, waits for processes, and stores the last exit status.

The project is organized into two main areas:

- `parsing/` contains tokenization, syntax checks, quote handling, variable
  expansion, environment management, and built-in implementations.
- `exec/` contains process creation, pipes, file descriptors, redirections,
  here-documents, built-in dispatch, and signal handling.

The shared data structures and function declarations are in `minishell.h`.

## Exit status

The shell keeps track of the status of the last command. It can be expanded in
another command:

```bash
ls no-such-file
echo $?
```

Common status values include `0` for success, `1` for a general error, and `127`
for a command that could not be found.
