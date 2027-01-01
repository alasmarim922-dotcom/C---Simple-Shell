#include "shell.h"

/**
 * print_environment - Print the current environment.
 *
 * Return: 0 on success, or 1 on output failure.
 */
int print_environment(void)
{
	int i;

	for (i = 0; environ[i] != NULL; i++)
	{
		if (printf("%s\n", environ[i]) < 0)
			return (1);
	}
	return (0);
}
