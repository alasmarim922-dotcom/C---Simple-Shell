#include "shell.h"

/**
 * main - entry point for simple_shell
 * @ac: argument count
 * @av: argument vector
 *
 * Return: exit status of the shell
 */
int main(int ac, char **av)
{
	(void)ac;

	return (run_shell(av[0]));
}
