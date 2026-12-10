#include "main.h"
/**
 * write_char - writes a single character to stdout
 * @c: the character to write
 *
 * Return: 1 on success, -1 on failure
 */
int write_char(char c)
{
	if (write(1, &c, 1) != 1)
		return (-1);
	return (1);
}
