#include "main.h"
/**
 * print_char - prints a single character from a va_list
 * @args: pointer to the va_list
 *
 * Return: number of characters printed (1), or -1 on failure
 */
int print_char(va_list *args)
{
	char c = (char)va_arg(*args, int);

	return (write_char(c));
}
