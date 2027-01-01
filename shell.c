#include "shell.h"

/**
 * parse_line - Allocate and populate an argument vector.
 * @line: Mutable input line.
 *
 * Return: Argument vector, or NULL on allocation failure.
 */
static char **parse_line(char *line)
{
	char **argv, *token;
	size_t count = 0;

	argv = malloc((strlen(line) + 1) * sizeof(*argv));
	if (argv == NULL)
		return (NULL);
	token = strtok(line, " \t\r\n");
	while (token != NULL)
	{
		argv[count++] = token;
		token = strtok(NULL, " \t\r\n");
	}
	argv[count] = NULL;
	return (argv);
}

/**
 * process_line - Handle a parsed command or built-in.
 * @line: Mutable input line.
 * @name: Shell executable name.
 * @number: Input line number.
 * @status: Last exit status.
 *
 * Return: 1 to stop the shell, otherwise 0.
 */
static int process_line(char *line, char *name, int number, int *status)
{
	char **argv = parse_line(line);
	int stop = 0;

	if (argv == NULL)
	{
		*status = 1;
		return (1);
	}
	if (argv[0] != NULL)
	{
		if (strcmp(argv[0], "exit") == 0)
			stop = 1;
		else if (strcmp(argv[0], "env") == 0)
			*status = print_environment();
		else
			*status = exec_cmd(name, argv, number);
	}
	free(argv);
	return (stop);
}

/**
 * run_shell - Read and process commands.
 * @prog_name: Shell executable name.
 *
 * Return: Last command exit status.
 */
int run_shell(char *prog_name)
{
	char *line = NULL;
	size_t cap = 0;
	int line_no = 0, last_status = 0;

	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "($) ", 4);
		if (getline(&line, &cap, stdin) == -1)
			break;
		line_no++;
		if (process_line(line, prog_name, line_no, &last_status))
			break;
	}
	free(line);
	return (last_status);
}
