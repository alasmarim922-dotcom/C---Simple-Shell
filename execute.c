#include "shell.h"
#include <sys/stat.h>

/**
 * check_command - Validate a resolved command before fork.
 * @path: Resolved path, possibly NULL.
 * @name: Shell executable name.
 * @command: Original command.
 * @number: Input line number.
 *
 * Return: 0 if valid, 126 if denied, or 127 if missing.
 */
static int check_command(char *path, char *name, char *command, int number)
{
	struct stat info;

	if (path == NULL)
	{
		fprintf(stderr, "%s: %d: %s: not found\n",
			name, number, command);
		return (127);
	}
	if (stat(path, &info) != 0 || !S_ISREG(info.st_mode)
	    || access(path, X_OK) != 0)
	{
		fprintf(stderr, "%s: %d: %s: Permission denied\n",
			name, number, command);
		return (126);
	}
	return (0);
}

/**
 * wait_command - Wait for a child process.
 * @pid: Child process ID.
 * @name: Shell executable name.
 *
 * Return: Child exit status, or 1 on failure.
 */
static int wait_command(pid_t pid, char *name)
{
	int status;

	if (waitpid(pid, &status, 0) < 0)
	{
		perror(name);
		return (1);
	}
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (1);
}

/**
 * exec_cmd - Resolve and execute an external command.
 * @prog_name: Shell executable name.
 * @argv: Argument vector.
 * @line_no: Input line number.
 *
 * Return: Command exit status.
 */
int exec_cmd(char *prog_name, char **argv, int line_no)
{
	char *path = resolve_command(argv[0]);
	int result = check_command(path, prog_name, argv[0], line_no);
	pid_t pid;

	if (result != 0)
	{
		free(path);
		return (result);
	}
	pid = fork();
	if (pid < 0)
	{
		perror(prog_name);
		free(path);
		return (1);
	}
	if (pid == 0)
	{
		execve(path, argv, environ);
		perror(prog_name);
		free(path);
		_exit(126);
	}
	free(path);
	return (wait_command(pid, prog_name));
}
