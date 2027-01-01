# Simple Shell

A simple UNIX command interpreter written in C.

## Compilation
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh

## Usage
Start interactive mode with: ./hsh
Enter commands such as: ls -l /tmp
Leave the shell with: exit

Non-interactive example:
printf 'ls -l /tmp\n' | ./hsh

## Features
- Execute commands with arguments.
- Find executable commands using PATH.
- Check command availability before fork.
- Support the exit and env built-ins.
- Handle blank lines and end-of-file.
- Pass the environment to executed programs.

## Files
- main.c: program entry point.
- shell.c: input, parsing, and execution.
- path.c: command lookup.
- builtins.c: environment printing.
- shell.h: shared declarations.

## Limitations
Pipes, redirections, quoting, and variable expansion are not supported.

## Testing
Check compilation, Betty style, PATH lookup, arguments,
unknown commands, exit, env, EOF, and memory management.

## Authors
See AUTHORS.
