#include "main.h"

/**
 * print_string - prints a string from a va_list
 * @args: pointer to the va_list
 *
 * Return: number of characters printed, or -1 on failure
 */
int print_string(va_list *args)
{
	char *s = va_arg(*args, char *);
	int count = 0;
	int r;

	if (s == NULL)
		s = "(null)";

	while (*s)
	{
		r = write_char(*s);
		if (r < 0)
			return (-1);
		count += r;
		s++;
	}
	return (count);
}
