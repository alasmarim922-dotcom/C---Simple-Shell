#include "shell.h"

/**
 * print_not_found - prints an sh-like command not found error
 * @prog_name: shell executable name (argv[0])
 * @cmd: command typed by the user
 * @line_no: current command line number
 */
static void print_not_found(char *prog_name, char *cmd, int line_no)
{
	fprintf(stderr, "%s: %d: %s: not found\n", prog_name, line_no, cmd);
}

/**
 * exec_cmd - forks and executes a command
 * @prog_name: shell executable name (argv[0])
 * @argv: argument vector ending with NULL
 * @line_no: current command line number
 *
 * Return: exit status of the executed command
 */
static int exec_cmd(char *prog_name, char **argv, int line_no)
{
	pid_t pid;
	int status = 0;

	pid = fork();
	if (pid < 0)
	{
		perror(prog_name);
		return (1);
	}
	if (pid == 0)
	{
		execve(argv[0], argv, environ);
		print_not_found(prog_name, argv[0], line_no);
		_exit(127);
	}
	if (waitpid(pid, &status, 0) < 0)
	{
		perror(prog_name);
		return (1);
	}
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}

/**
 * run_shell - reads lines, strips spaces with strtok, and runs commands
 * @prog_name: shell executable name (argv[0])
 *
 * Return: last exit status
 */
int run_shell(char *prog_name)
{
	char *line = NULL, *token;
	size_t cap = 0;
	ssize_t nread;
	int line_no = 0, last_status = 0;
	char *argv[2];

	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "($) ", 4);
		nread = getline(&line, &cap, stdin);
		if (nread == -1)
			break;
		line_no++;
		token = strtok(line, " \t\r\n");
		if (token == NULL)
			continue;
		argv[0] = token;
		argv[1] = NULL;
		last_status = exec_cmd(prog_name, argv, line_no);
	}
	free(line);
	return (last_status);
}
