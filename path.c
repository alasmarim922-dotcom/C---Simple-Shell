#include "shell.h"
#include <sys/stat.h>

/**
 * executable_file - Check whether a path is an executable regular file.
 * @path: Path to inspect.
 *
 * Return: 1 if executable, otherwise 0.
 */
static int executable_file(char *path)
{
	struct stat info;

	return (stat(path, &info) == 0 && S_ISREG(info.st_mode)
		&& access(path, X_OK) == 0);
}

/**
 * search_path - Search directories in PATH for a command.
 * @command: Command name.
 * @path: Value of the PATH environment variable.
 *
 * Return: Allocated executable path, or NULL.
 */
static char *search_path(char *command, char *path)
{
	char *end, *candidate, *denied = NULL;
	struct stat info;
	size_t length;

	while (1)
	{
		end = strchr(path, ':');
		length = end ? (size_t)(end - path) : strlen(path);
		candidate = malloc(length + strlen(command) + 2);
		if (candidate == NULL)
		{
			free(denied);
			return (NULL);
		}
		if (length)
		{
			memcpy(candidate, path, length);
			candidate[length] = '/';
			strcpy(candidate + length + 1, command);
		}
		else
			strcpy(candidate, command);
		if (executable_file(candidate))
		{
			free(denied);
			return (candidate);
		}
		if (denied == NULL && stat(candidate, &info) == 0)
			denied = candidate;
		else
			free(candidate);
		if (end == NULL)
			break;
		path = end + 1;
	}
	return (denied);
}

/**
 * resolve_command - Resolve a command before creating a child process.
 * @command: Command name or path.
 *
 * Return: Allocated executable path, or NULL.
 */
char *resolve_command(char *command)
{
	int i;
	struct stat info;

	if (strchr(command, '/') != NULL)
	{
		if (stat(command, &info) == 0)
			return (strdup(command));
		return (NULL);
	}
	for (i = 0; environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], "PATH=", 5) == 0)
			return (search_path(command, environ[i] + 5));
	}
	return (NULL);
}
