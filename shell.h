#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

extern char **environ;

int print_environment(void);
int exec_cmd(char *prog_name, char **argv, int line_no);
int run_shell(char *prog_name);
char *resolve_command(char *command);

#endif
