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
 * exec_cmd - forks and executes a single command without arguments
 * @prog_name: shell executable name (argv[0])
 * @cmd: executable path to run
 * @line_no: current command line number
 *
 * Return: exit status of the executed command
 */
static int exec_cmd(char *prog_name, char *cmd, int line_no)
{
	pid_t pid;
	int status = 0;
	char *argv[2];

	argv[0] = cmd;
	argv[1] = NULL;

	pid = fork();
	if (pid < 0)
	{
		perror(prog_name);
		return (1);
	}
	if (pid == 0)
	{
		execve(cmd, argv, environ);
		print_not_found(prog_name, cmd, line_no);
		_exit(127);
	}
	if (waitpid(pid, &status, 0) < 0)
	{
		perror(prog_name);
		return (1);
	}
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (0);
}

/**
 * run_shell - runs the simple_shell 0.1 read-eval loop
 * @prog_name: shell executable name (argv[0])
 *
 * Return: exit status of the last command
 */
int run_shell(char *prog_name)
{
	char *line = NULL;
	size_t len = 0;
	ssize_t nread;
	int interactive = isatty(STDIN_FILENO);
	int line_no = 0;
	int last_status = 0;

	while (1)
	{
		if (interactive)
			write(STDOUT_FILENO, "#cisfun$ ", 9);
		nread = getline(&line, &len, stdin);
		if (nread == -1)
		{
			if (interactive)
				write(STDOUT_FILENO, "\n", 1);
			break;
		}
		line_no++;
		if (line[nread - 1] == '\n')
			line[nread - 1] = '\0';
		if (line[0] == '\0')
			continue;
		last_status = exec_cmd(prog_name, line, line_no);
	}
	free(line);
	return (last_status);
}
